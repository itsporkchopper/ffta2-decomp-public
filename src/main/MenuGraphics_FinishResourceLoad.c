#include "types.h"
typedef struct { u32 f0; u8 *f4; u32 f8, fc, f10; u8 *f14; s32 f18; u32 f1c, f20; } O;
extern s32 FileEntry_IsDone(void);
extern void FileEntry_Close(u32 h);
extern void MI_CpuCopy8(void *src, void *dst, u32 n);
extern u8 *Mem_AllocSigned(u32 a, u32 n);
extern void Mem_FreeAny(void *p);
s32 MenuGraphics_FinishResourceLoad(O *o)
{
    u32 a;
    if (o->f0 == 0) {
        return 1;
    }
    if (FileEntry_IsDone() != 0) {
    a = 5;
    if (o->f20 & 1) {
        a = o->f1c;
    }
    FileEntry_Close(o->f0);
    o->f0 = 0;
    MI_CpuCopy8(o->f4, &o->f8, 4);
    MI_CpuCopy8(o->f4 + 4, &o->fc, 4);
    MI_CpuCopy8(o->f4 + 8, &o->f10, 4);
    o->f14 = Mem_AllocSigned(a, o->f10);
    MI_CpuCopy8(o->f4 + 12, o->f14, o->f10);
    o->f18 = -1;
    Mem_FreeAny(o->f4);
    o->f4 = 0;
    return 1;
    }
    return 0;
}
