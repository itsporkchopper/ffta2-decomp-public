#include "types.h"

typedef struct {
    u8 pad0[0x24];
    u8 n24;
    u8 n25;
    u8 n26;
    u8 pad27;
    u32 f28;
    u8 *f2c;
    u8 *f30;
    u8 *f34;
    u8 *f38;
    u8 *f3c;
} Obj;

extern void *Mem_AllocByCategory(u32, u32);
extern void MI_CpuFill8(void *, u32, u32);

void EfxAux_AllocPlaybackBuffers(Obj *o)
{
    o->f28 = 0;
    if (o->n24 != 0) {
        o->f2c = Mem_AllocByCategory(o->n24 << 2, 0);
        MI_CpuFill8(o->f2c, 0, o->n24 << 2);
    }
    if (o->n25 == 0) return;
    o->f30 = Mem_AllocByCategory(o->n25 << 4, 0);
    MI_CpuFill8(o->f30, 0, o->n25 << 4);
    o->f34 = Mem_AllocByCategory(o->n25 << 4, 0);
    MI_CpuFill8(o->f34, 0, o->n25 << 4);
    o->f38 = Mem_AllocByCategory(o->n25 << 2, 0);
    MI_CpuFill8(o->f38, 0, o->n25 << 2);
    o->f3c = Mem_AllocByCategory(o->n25 << 6, 0);
    MI_CpuFill8(o->f3c, 0, o->n25 << 6);
}
