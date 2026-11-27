#include "types.h"
typedef struct { u32 f0; u32 f4; u32 f8; u32 fc; } E16;
typedef struct { E16 e[9]; u8 pad[0x4770 - 0x90]; u8 f4770; } G;
extern G *gMenuGraphicsUnitResourceState;
extern struct { u32 pad[5]; u32 f14; u32 f18; u32 f1c; } gMenuGraphicsSharedSubObjResource5LoadPrefix;
extern struct { u32 pad[4]; u32 f10; u32 f14; u32 f18; } gMenuGraphicsUnitStripObjPaletteResource;
extern void MenuGraphics_ReleaseStateWhenReadsComplete(void);
extern void *ResourceHeap_Alloc(s32, s32);
extern void MI_CpuFill8(void *, s32, s32);
#pragma opt_strength_reduction off
void MenuGraphics_InitializeState(void)
{
    u32 i;
    MenuGraphics_ReleaseStateWhenReadsComplete();
    gMenuGraphicsUnitResourceState = ResourceHeap_Alloc(4, 0x579c);
    MI_CpuFill8(gMenuGraphicsUnitResourceState, 0, 0x579c);
    i = 0;
    goto cond;
body:
    gMenuGraphicsUnitResourceState->e[i].f8 = gMenuGraphicsSharedSubObjResource5LoadPrefix.f1c + i * 0x280;
    gMenuGraphicsUnitResourceState->e[i].fc = gMenuGraphicsUnitStripObjPaletteResource.f18 + i * 0x20 + 0xe0;
    i++;
cond:
    if (i < 9) goto body;
    gMenuGraphicsUnitResourceState->f4770 = 0;
}
