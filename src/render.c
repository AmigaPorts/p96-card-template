/* SPDX-License-Identifier: MPL-2.0 */
#include "render.h"

#define __NOLIBBASE__
#include <proto/exec.h>
#include <proto/rtg3d.h>

LONG publishRenderProvider(struct ExecBase* SysBase, struct RenderRegistration* registration,
    CONST_STRPTR cardName, APTR boardMemoryBase, ULONG boardNumber, APTR board,
    const struct RTG3DOperations* operations)
{
    if (registration->registry || !cardName || !boardMemoryBase || !operations ||
        operations->size < sizeof(*operations) || operations->abiVersion != RTG3D_ABI_VERSION) {
        return RTG3D_INVALID;
    }

    struct Library* RTG3DBase = OpenLibrary("rtg3d.library", RTG3D_ABI_VERSION);

    if (!RTG3DBase) {
        return RTG3D_NO_PROVIDER;
    }

    registration->provider.size = sizeof(registration->provider);
    registration->provider.abiVersion = RTG3D_ABI_VERSION;
    registration->provider.cardName = cardName;
    registration->provider.boardMemoryBase = boardMemoryBase;
    registration->provider.board = board;
    registration->provider.operations = operations;
    registration->provider.boardNumber = boardNumber;

    LONG status = RTG3DRegisterProvider(&registration->provider);

    if (status != RTG3D_OK) {
        CloseLibrary(RTG3DBase);
        return status;
    }

    registration->registry = RTG3DBase;
    return RTG3D_OK;
}

LONG withdrawRenderProvider(struct ExecBase* SysBase, struct RenderRegistration* registration)
{
    struct Library* RTG3DBase = registration->registry;

    if (!RTG3DBase) {
        return RTG3D_OK;
    }

    LONG status = RTG3DUnregisterProvider(&registration->provider);

    if (status == RTG3D_OK) {
        registration->registry = NULL;
        CloseLibrary(RTG3DBase);
    }

    return status;
}
