#include "types.h"
typedef struct { u8 p0[0x20]; s16 f20, f22; u8 p1[0x44]; u8 f68[0x5c]; s32 : 2; s32 f : 1; } G;
extern G *data_0212eea8;
extern s32 func_0208f200();
extern void func_0208c174();
extern void func_0208c1f4();
BOOL func_0209001c(s32 a, s32 b, s32 c, s32 d, s32 e)
{
    if (func_0208f200() == 0) return 0;
    if (data_0212eea8->f != 0) return 0;
    if (a == data_0212eea8->f20 && b == data_0212eea8->f22) return 1;
    switch (d) {
    case 0:
        func_0208c174(data_0212eea8->f68, data_0212eea8->f20, data_0212eea8->f22, a, b, c, e);
        break;
    case 1:
        func_0208c1f4(data_0212eea8->f68, data_0212eea8->f20, data_0212eea8->f22, a, b, c, e);
        break;
    default:
        return 0;
    }
    return 1;
}
