#include "types.h"

typedef struct O { u8 pad[0x1c]; u32 f1c; } O;
extern s32 MenuGraphics_GetSceneTaskIndex(void);
extern void TransferQueue_Push(s32 a, s32 b, s32 c, u32 d);
extern void *Mem_AllocByCategory(u32 a, s32 b);
extern void MI_CpuFill8(void *p, s32 a, u32 b);
extern void DC_FlushRange(void *p, u32 a);
extern void GX_LoadBG3Scr(void *p, s32 a, u32 b);
extern void Mem_FreeAny(void *p);
extern void Efx_ReleaseBg3PayloadBuffers(void *o);

void Efx_ClearBg3Resource(O *o)
{
    void *h;
    if (o->f1c != 0) {
        if (MenuGraphics_GetSceneTaskIndex() != 0x13) {
            TransferQueue_Push(0xd, 0, 0, o->f1c);
        } else {
            h = Mem_AllocByCategory(o->f1c, 2);
            MI_CpuFill8(h, 0, o->f1c);
            DC_FlushRange(h, o->f1c);
            GX_LoadBG3Scr(h, 0, o->f1c);
            Mem_FreeAny(h);
        }
    }
    Efx_ReleaseBg3PayloadBuffers(o);
}
