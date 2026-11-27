#include "types.h"

typedef struct {
    u8 f0;
    u8 pad[0xb];
    u8 fc;
    u8 fd;
    u8 pad2[0x3f2];
    u16 f400[1];
} G;

typedef struct {
    u32 f0;
    u32 f4;
    G *f8;
} H;

extern H gMenuWidgetGridContentFlowObject;
extern u32 MenuWidget_CollectFilteredEntryIdsThunk(u32, void *, u32);

#pragma opt_common_subs off
s32 MenuWidget_CanStepCompositeListSelection(s32 a)
{
    u32 buf;
    u8 k;
    G *g;
    if (a == 0) return 0;
    g = gMenuWidgetGridContentFlowObject.f8;
    k = g->f0;
    if (k == 0) goto L1;
    if (k == 1) goto L2;
    if (k != 3) goto Lend;
L1:
    if (g->fc == 0) return 0;
    if (((u16 *)((u8 *)gMenuWidgetGridContentFlowObject.f8 + gMenuWidgetGridContentFlowObject.f8->fd * 12 + 0x400))[9] >= 2) return 1;
    goto Lend;
L2:
    if (MenuWidget_CollectFilteredEntryIdsThunk(0x40000000, &buf, 2) >= 2) return 1;
Lend:
    return 0;
}
