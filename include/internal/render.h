/* SPDX-License-Identifier: MPL-2.0 */
#ifndef EXAMPLE_CARD_RENDER_H
#define EXAMPLE_CARD_RENDER_H

#include <rtg3d/driver.h>

struct ExecBase;
struct Library;

struct RenderRegistration {
    struct Library* registry;
    struct RTG3DProvider provider;
};

LONG publishRenderProvider(struct ExecBase* SysBase, struct RenderRegistration* registration,
    CONST_STRPTR cardName, APTR boardMemoryBase, ULONG boardNumber, APTR board,
    const struct RTG3DOperations* operations);
LONG withdrawRenderProvider(struct ExecBase* SysBase, struct RenderRegistration* registration);

#endif
