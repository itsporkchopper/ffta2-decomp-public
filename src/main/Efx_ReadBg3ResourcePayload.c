#include "types.h"

typedef struct O { u8 pad[0x10]; u32 f10, f14; u16 f18; u16 pad2; u32 f1c, f20, f24, f28, f2c; } O;
extern void Efx_ReleaseBg3PayloadBuffers(O *o);
extern void MI_CpuCopy8(void *dst, void *src, u32 n);
extern void *Mem_AllocByCategory(u32 a, s32 b);
extern void *Mem_AllocTailByCategory(u32 a, s32 b);

u8 *Efx_ReadBg3ResourcePayload(O *o, u8 *out)
{
    Efx_ReleaseBg3PayloadBuffers(o);
    MI_CpuCopy8(out, &o->f10, 4);
    MI_CpuCopy8(out + 4, &o->f14, 4);
    MI_CpuCopy8(out + 8, &o->f18, 2);
    MI_CpuCopy8(out + 10, &o->f1c, 4);
    out += 14;
    if (o->f18 == 8) {
        o->f20 = (u32)Mem_AllocByCategory(0x200, 0);
        o->f24 = (u32)Mem_AllocByCategory(0x200, 0);
        MI_CpuCopy8(out, (void *)o->f20, 0x200);
        out += 0x200;
        o->f28 = (u32)Mem_AllocTailByCategory(o->f1c, 2);
        MI_CpuCopy8(out, (void *)o->f28, o->f1c);
        out += o->f1c;
    } else {
        o->f2c = (u32)Mem_AllocTailByCategory(o->f1c, 2);
        MI_CpuCopy8(out, (void *)o->f2c, o->f1c);
        out += o->f1c;
    }
    return out;
}
