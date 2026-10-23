#include "types.h"
typedef struct { u16 f0; u16 f2; u8 f4, f5, f6; u8 p[0x100 - 7 + 0xa8 - 0]; u16 fa8; } G;
typedef struct { u8 p[0x11]; u8 f11; u8 q[2]; u16 f14; } T;
extern G *data_0212eea8;
extern T *data_0212eec0;
extern s32 func_0208f048(void);
extern s32 func_0208f268(void);
#pragma opt_strength_reduction off
void func_0208f100(u16 a, u8 *b)
{
    s32 i;
    u32 c;
    if (func_0208f048() == 0) return;
    if (func_0208f268() == 0) return;
    data_0212eea8->f2 = a;
    if (b != 0) {
        data_0212eea8->f4 = b[0];
        data_0212eea8->f5 = b[1];
        c = b[2];
    } else {
        data_0212eea8->f4 = 0;
        data_0212eea8->f5 = 0;
        c = 0xff;
    }
    data_0212eea8->f6 = c;
    i = 0;
    if (data_0212eea8->f5 == 4) data_0212eea8->f5 = 0;
    ((u16 *)((u8 *)data_0212eea8 + 0x100))[0xa8 / 2] = i;
    goto cond;
body:
    if (data_0212eea8->f2 == ((T *)((u8 *)data_0212eec0 + i * 0x14))->f14) {
        ((u16 *)((u8 *)data_0212eea8 + 0x100))[0xa8 / 2] = i;
        goto done;
    }
    i++;
cond:
    if (i < ((volatile T *)data_0212eec0)->f11) goto body;
done:
    data_0212eea8->f0 = 3;
}
