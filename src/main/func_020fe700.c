#include "types.h"
typedef struct { u8 pad[0x81]; u8 b81; u8 b82; u8 b83; u8 b84; u8 b85; } O;
extern const u8 data_0211b708[];
extern s16 data_02114774[];
extern s32 func_02019d3c(s32 a, s32 b);
extern u8 *func_020b1888(void *a, s32 b);
extern void func_020b0b90(void *a, u8 b);
void func_020fe700(O *o)
{
    u32 n;
    u32 r;
    s32 sn;
    if (o->b82 == 4) return;
    n = data_0211b708[o->b82];
    switch (o->b82) {
    case 0:
        r = (u16)func_02019d3c(o->b83 << 14, n);
        break;
    case 1:
        r = (u16)func_02019d3c((n - o->b83) << 14, n);
        break;
    case 2:
        r = 0;
        break;
    }
    sn = data_02114774[((s32)r >> 4) * 2];
    *(s16 *)(func_020b1888((u8 *)o + 0x24, 0xd) + 0xe) = o->b81 - (sn * 4) / 0x1000;
    if (++o->b83 >= n) {
        o->b83 = 0;
        if (++o->b82 == 3) o->b82 = 0;
    }
    if (++o->b85 < 0x10) return;
    o->b85 = 0;
    if (++o->b84 >= 4) o->b84 = 0;
    func_020b0b90(func_020b1888((u8 *)o + 0x24, 0xe), o->b84 + 0x43);
}
