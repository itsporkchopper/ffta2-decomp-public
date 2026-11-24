#include "types.h"
typedef struct { u32 f0; u8 *f4; u32 f8, fc, f10, f14; u8 *f18; s32 f1c; u32 f20; u32 a:1; u32 b:1; u32 c:1; } O;
extern u32 G2S_GetBG0ScrPtr();
extern u32 G2S_GetBG1ScrPtr();
extern u32 G2S_GetBG2ScrPtr();
extern u32 G2S_GetBG3ScrPtr();
extern void MI_CpuFill8(u32 a, u32 b, u32 c);
extern void Mem_FreeAny(u8 *p);
extern void ResourceHeap_Free(u32 a, u8 *p);
extern void Mem_FreeThunk(u8 *p);
void func_021025a8(O *o, u32 a, s32 c)
{
    if (o->f1c != -1) {
        if (c != 0) {
            u32 r;
            switch (a) {
            case 0:
                r = G2S_GetBG0ScrPtr();
                break;
            case 1:
                r = G2S_GetBG1ScrPtr();
                break;
            case 2:
                r = G2S_GetBG2ScrPtr();
                break;
            case 3:
                r = G2S_GetBG3ScrPtr();
                break;
            }
            MI_CpuFill8(r, 0, o->f14);
        }
        o->f1c = -1;
    }
    if (o->f18 != 0) {
        if (o->b == 1) {
            Mem_FreeAny(o->f18);
        } else if (o->c == 1) {
            ResourceHeap_Free(4, o->f18);
        } else {
            Mem_FreeThunk(o->f18);
        }
        o->f18 = 0;
    }
}
