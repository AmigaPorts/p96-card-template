# Driver interface

MiniGL, GLES2 and GLES3 own their public APIs and context state. Driver code owns hardware discovery, command encoding, GPU memory, queues and presentation. A frontend lowers its state to the shared interface. The selected `.card` translates that work to its GPU.

## Current implementation

| Path | Hardware access today |
| --- | --- |
| NVIDIA | MiniGL and the PC GLES paths call NVIDIA-specific interfaces on `nvidia.card`. |
| Intel | `intelgfx.card` exports its own 3D interface. The GLES2 integration is in development. |
| Raspberry Pi | The existing GLES backends use VideoCore directly. They can continue to do so while the PC adapters are developed. |

`rtg3d.library` defines the **draft** shared ABI. On Intel hardware, a test provider passed board selection, context lifetime, queued clears and GPU presentation. The production card and frontend adapters are still in development.

## Board selection and lifetime

1. A driver claims its PCI device through `pcie.library`, installs the normal Picasso96 callbacks, then publishes one provider per initialized board. It passes the board memory base and board number assigned by Picasso96. Failure to publish leaves normal 2D and display operation available.
2. The frontend supplies the Picasso96 bitmap that owns the drawable. For an Amiga window, use the bitmap of its screen and supply the drawable's width and height. Zero for both dimensions selects the bitmap size. The registry resolves `P96BMA_BOARDMEMBASE` while the bitmap is locked. When the driver supplies a board number and the frontend supplies a valid mode ID, compare the number against `P96IDA_BOARDNUMBER`. `RTG3D_BOARD_UNKNOWN` and `INVALID_ID` skip that cross-check. Frontend-created offscreen targets inherit the context's provider.
3. Keep the drawable valid during open. Initialize the binding with its size and ABI version and zero the remaining fields. The registry retains the card library and serializes lookup against provider withdrawal. Calls into the provider run outside the registry lock. A busy withdrawal leaves the provider intact. Keep the registry open while the binding is live and close the original binding to release the context and its card reference.
4. Keep a binding on its original board until closed. A drawable moving to another board requires a new binding. Before presentation, the driver validates and pins the destination bitmap through completion. Its presentation path may use scanout, overlay or a GPU copy, as supported by Picasso96 and the hardware.

## ABI and submission

[`rtg3d_lib.sfd`](https://github.com/AmigaPorts/rtg3d.library/blob/main/sfd/rtg3d_lib.sfd) defines the Exec library vectors for registration, withdrawal, open and close. [`driver.h`](https://github.com/AmigaPorts/rtg3d.library/blob/main/include/rtg3d/driver.h) defines the card callback table. The entry points use the generated 68k register ABI. Callback pointers use the ordinary m68k C stack ABI. The production card vectors for Picasso96 and the public MiniGL and GLES SFDs retain their existing layouts.

Initialize `size` fields to the structure size the caller knows and set each `abiVersion` to the requested major ABI. Receivers validate the required prefix before access. Add optional operations at the end of the table and declare corresponding capability bits. Incompatible changes require a new major ABI. Handles are scoped to a binding. Zero is reserved for absent resources and fences.

- **Programs.** Pass GLSL sources, stages, the language version and any explicit pre-link attribute bindings. If the caller supplies the attribute binding fields and the compiler cannot honor them, linking fails. Fixed-function frontends may generate shaders. The driver owns compilation, linking, GPU binaries and reflection. Reflection indices are zero-based for each interface. Locations are the final linked uniform or attribute slots.
- **Resources.** A buffer describes its byte size. A 2D image describes its dimensions, level count and sized GL internal format. Buffer copies use byte offsets. Image transfers use a rectangle, mip level and byte stride, with bytes in the resource format. For example, RGBA8 orders red, green, blue and alpha bytes. Reject unsupported formats and operations explicitly.
- **Commands.** Submit clears, draws and dispatches in order. Masks and enum-valued fields use the matching GL constants. Color write masks use bits 0–3 for RGBA. Raster and clear rectangles use render-target pixels with the GL lower-left origin. Present rectangles use bitmap pixels with the top-left origin. A queued command snapshots its scalar fields and referenced CPU data before returning. The provider keeps GPU resources alive through retirement, even after the caller releases a handle.
- **Synchronization.** A successful nonempty submission receives a fence and may return while the GPU is running. Preserve command and upload order within the binding. Use explicit waits for CPU-visible readback and completion dependencies. On submit, `RTG3D_BUSY` means the whole batch can be retried. On poll, it means the fence is pending. Once work is accepted, a later execution failure is a device error. Never replay partially executed commands.
- **Default target and presentation.** A null draw or clear target selects the context's drawable. Source handle zero presents that drawable. Queue same-board presentation after the supplied fence and return a completion fence. Use the card's presentation path to move or display GPU pixels. Reject a destination owned by another card.

Update the SFD and header in `rtg3d.library` and keep this guide in sync when the interface changes. Verify generated library-vector offsets and exercise a rendered frame through each adapted frontend on hardware.
