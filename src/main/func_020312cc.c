#include "types.h"
extern s32 func_02030e0c(u8 *p, s32 a, s32 b);
extern s32 func_020334f0(u8 *p, s32 a, s32 b);
extern s32 func_02032bb8(u8 *p, s32 a, s32 b);
extern s32 func_02031c98(u8 *p, s32 a, s32 b);
extern s32 func_02040ee4(u8 *p, s32 a, s32 b);
extern s32 func_020e7f04(u8 *p, s32 a, s32 b);
extern s32 func_0204a758(u8 *p, s32 a, s32 b);
extern s32 func_020d1020(u8 *p, s32 a, s32 b);
extern s32 func_020d6478(u8 *p, s32 a, s32 b);
extern s32 func_020d6cec(u8 *p, s32 a, s32 b);
extern s32 func_020f0214(u8 *p, s32 a, s32 b);
extern s32 func_020f9ca8(u8 *p, s32 a, s32 b);
s32 func_020312cc(u8 *p, s32 a, s32 b)
{
    switch (*p) {
    case 0: return func_02030e0c(p, a, b);
    case 2: return func_020334f0(p, a, b);
    case 5: return func_02032bb8(p, a, b);
    case 0xa2: return func_02031c98(p, a, b);
    case 0xd: return func_02040ee4(p, a, b);
    case 0xe: return func_020e7f04(p, a, b);
    case 0xd2: return func_0204a758(p, a, b);
    case 0xd4: return func_020d1020(p, a, b);
    case 0xd5: return func_020d6478(p, a, b);
    case 0xd6: return func_020d6cec(p, a, b);
    case 1: case 3: case 4: case 6: case 7: case 8: case 9: case 10: case 11: case 12: break;
    case 0xf: return func_020f0214(p, a, b);
    case 0x10: return func_020f9ca8(p, a, b);
    }
    return 0;
}
