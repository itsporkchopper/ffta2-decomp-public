#include "types.h"
typedef struct { u16 f0; u16 f2; u8 f4, f5, f6; u8 p[0x100 - 7 + 0xa8 - 0]; u16 fa8; } G;
typedef struct { u8 p[0x11]; u8 f11; u8 q[2]; u16 f14; } T;
extern G *data_0212eea8;
extern T *data_0212eec0;
extern s32 func_0208f048(void);
extern s32 func_0208f268(void);

static inline void set1(u16 a, u8 *b)
{
    data_0212eea8->f2 = a;
    if (b != 0) {
        data_0212eea8->f4 = b[0];
        data_0212eea8->f5 = b[1];
        data_0212eea8->f6 = b[2];
    } else {
        data_0212eea8->f4 = 0;
        data_0212eea8->f5 = 0;
        data_0212eea8->f6 = 0xff;
    }
}

#pragma opt_strength_reduction off
#pragma opt_propagation off
void func_0208f100(u16 a, u8 *b)
{
    G *g;
    s32 i;
    T *t;
    T **pt;
    if (func_0208f048() == 0) return;
    if (func_0208f268() == 0) return;
    set1(a, b);
    if (((volatile G *)data_0212eea8)->f5 == 4) data_0212eea8->f5 = 0;
    i = 0;
    pt = &data_0212eec0;
    ((u16 *)((u8 *)data_0212eea8 + 0x100))[0xa8 / 2] = i;
    g = data_0212eea8;
    t = *pt;
    goto cond;
body:
    if (g->f2 == ((T *)((u8 *)t + i * 0x14))->f14) {
        ((u16 *)((u8 *)g + 0x100))[0xa8 / 2] = i;
        goto done;
    }
    i++;
cond:
    if (i < ((volatile T *)t)->f11) goto body;
done:
    data_0212eea8->f0 = 3;
}
