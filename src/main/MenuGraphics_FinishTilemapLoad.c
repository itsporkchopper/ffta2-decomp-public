#include "types.h"
typedef struct { u32 f0; u8 *f4; u32 f8, fc, f10, f14; u8 *f18; s32 f1c; u32 f20; u32 a:1; u32 b:1; u32 c:1; } O;
extern s32 FileEntry_IsDone(void);
extern void FileEntry_Close(u32 h);
extern void MI_CpuCopy8(void *src, void *dst, u32 n);
extern u32 Mem_AllocByCategory(u32 a, u32 b);
extern u32 ResourceHeap_Alloc(u32 a, u32 n);
extern u32 Mem_AllocSigned(u32 a, u32 n);
extern void Mem_FreeAny(void *p);
s32 MenuGraphics_FinishTilemapLoad(O *o)
{
    u32 k;
    if (o->f0 == 0) {
        return 1;
    }
    if (FileEntry_IsDone() != 0) {
        k = 5;
        if (o->a) {
            k = o->f20;
        }
        FileEntry_Close(o->f0);
        o->f0 = 0;
        MI_CpuCopy8(o->f4, &o->f8, 4);
        MI_CpuCopy8(o->f4 + 4, &o->fc, 4);
        MI_CpuCopy8(o->f4 + 8, &o->f10, 4);
        MI_CpuCopy8(o->f4 + 12, &o->f14, 4);
        if (o->b == 1) {
            o->f18 = (u8 *)Mem_AllocByCategory(o->f14, 0);
        } else if (o->c == 1) {
            o->f18 = (u8 *)ResourceHeap_Alloc(4, o->f14);
        } else {
            o->f18 = (u8 *)Mem_AllocSigned(k, o->f14);
        }
        MI_CpuCopy8(o->f4 + 16, o->f18, o->f14);
        o->f1c = -1;
        Mem_FreeAny(o->f4);
        o->f4 = 0;
        return 1;
    }
    return 0;
}
