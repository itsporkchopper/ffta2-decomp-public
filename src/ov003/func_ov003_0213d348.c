#include "types.h"
typedef struct { u8 pad0[4]; s32 x; s32 y; u8 pad1[0x30 - 0xc]; } E;
typedef struct {
    u8 pad0[0x108]; s16 idx;
    u8 pad1[0x118 - 0x10a]; s32 px; s32 py;
    u8 pad2[0x8360 - 0x120]; E *arr;
} S;
extern S *data_ov003_0213f0a0;
extern s32 func_020ca3f8(u8 *x, u8 *y);
s32 func_ov003_0213d348(void)
{
    u8 x;
    u8 y;
    if (func_020ca3f8(&x, &y) != 0) {
        s32 xx = x;
        s32 i = data_ov003_0213f0a0->idx;
        E *e = (E *)((u8 *)data_ov003_0213f0a0->arr + i * 0x30u);
        s32 l = e->x + data_ov003_0213f0a0->px / 4096 - 8;
        s32 t = e->y + data_ov003_0213f0a0->py / 4096 - 8;
        s32 h = l + 16;
        s32 v = t + 16;
        s32 yy;
        s32 in;
        yy = y;
        if (xx < l || xx > h) {
            in = 0;
        } else if (yy < t || yy > v) {
            in = 0;
        } else {
            in = 1;
        }
        if (in) {
            return i;
        }
    }
    return -1;
}
