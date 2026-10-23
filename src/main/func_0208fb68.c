#include "types.h"
typedef struct { u32 p0[3]; u32 f0c; u8 p1[0x20]; u8 p2[0x96]; u8 p3[0x20]; u8 bits[8]; } G;
extern G *data_0212eea8;
extern s32 func_0208f200();
void func_0208fb68(s32 a, s32 b)
{
    if (func_0208f200() == 0) return;
    if ((u32)a >= 0x40) return;
    if (b != 0) {
        data_0212eea8->bits[(u32)a >> 3] &= ~(1 << (a % 8));
    } else {
        data_0212eea8->bits[(u32)a >> 3] |= (1 << (a % 8));
    }
    data_0212eea8->f0c |= 0x80;
}
