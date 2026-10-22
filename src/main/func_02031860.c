#include "types.h"
extern s32 func_020313d0(u8 *p, s32 a, s32 b);
extern s32 func_020337a0(u8 *p, s32 a, s32 b);
extern s32 func_02032cc0(u8 *p, s32 a, s32 b);
extern s32 func_02031d30(u8 *p, s32 a, s32 b);
extern s32 func_02040f58(u8 *p, s32 a, s32 b);
extern s32 func_020e7fe4(u8 *p, s32 a, s32 b);
extern s32 func_0204a7b8(u8 *p, s32 a, s32 b);
extern s32 func_020d1e5c(u8 *p, s32 a, s32 b);
extern s32 func_020d66b8(u8 *p, s32 a, s32 b);
extern s32 func_020d6d28(u8 *p, s32 a, s32 b);
extern s32 func_020f0314(u8 *p, s32 a, s32 b);
extern s32 func_020f9cf4(u8 *p, s32 a, s32 b);
s32 func_02031860(u8 *p, s32 a, s32 b)
{
    switch (*p) {
    case 0: return func_020313d0(p, a, b);
    case 2: return func_020337a0(p, a, b);
    case 5: return func_02032cc0(p, a, b);
    case 0xa2: return func_02031d30(p, a, b);
    case 0xd: return func_02040f58(p, a, b);
    case 0xe: return func_020e7fe4(p, a, b);
    case 0xd2: return func_0204a7b8(p, a, b);
    case 0xd4: return func_020d1e5c(p, a, b);
    case 0xd5: return func_020d66b8(p, a, b);
    case 0xd6: return func_020d6d28(p, a, b);
    case 1: case 3: case 4: case 6: case 7: case 8: case 9: case 10: case 11: case 12: break;
    case 0xf: return func_020f0314(p, a, b);
    case 0x10: return func_020f9cf4(p, a, b);
    }
    return 0;
}
