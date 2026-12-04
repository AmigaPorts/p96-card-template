# Picasso96 card driver template

A standalone AmigaOS 3.x `.card` project, structured like [nvidia.card](https://github.com/AmigaPorts/nvidia.card). It includes a Picasso96 Resident, build and formatting rules, and the draft shared driver ABI for MiniGL, GLES2 and GLES3. The example builds without claiming any hardware.

- [Driver interface and integration](docs/driver-interface.md)
- [AmigaPorts code style](https://github.com/AmigaPorts/graphics.library/blob/main/CODE_STYLING.md)

Build with the `amigadev/crosstools:m68k-amigaos` toolchain.

```sh
cmake -S . -B build -DM68K_CPU=custom -DM68K_FPU=custom -DM68K_CRT=custom \
    -DCMAKE_BUILD_TYPE=Release -DCMAKE_INSTALL_PREFIX="$PWD/install"
cmake --build build
ctest --test-dir build --output-on-failure
cmake --install build
```

The install contains the SFD and SDK headers. `example.card` is a compile-checked starting point for a driver.
