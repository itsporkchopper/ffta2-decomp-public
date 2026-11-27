#include "types.h"
extern s32 EfxElement_UpdateCommonState(u8 *p, s32 a, s32 b);
extern s32 func_020337a0(u8 *p, s32 a, s32 b);
extern s32 func_02032cc0(u8 *p, s32 a, s32 b);
extern s32 EfxElement_UpdateWithTransformedPosition(u8 *p, s32 a, s32 b);
extern s32 func_02040f58(u8 *p, s32 a, s32 b);
extern s32 func_020e7fe4(u8 *p, s32 a, s32 b);
extern s32 func_0204a7b8(u8 *p, s32 a, s32 b);
extern s32 func_020d1e5c(u8 *p, s32 a, s32 b);
extern s32 func_020d66b8(u8 *p, s32 a, s32 b);
extern s32 EfxElement_UpdateFog(u8 *p, s32 a, s32 b);
extern s32 func_020f0314(u8 *p, s32 a, s32 b);
extern s32 EfxElement_UpdateDualScreen3D(u8 *p, s32 a, s32 b);
s32 EfxElement_UpdateByKind(u8 *element, s32 nodeContext, s32 increment)
{
    switch (*element) {
    case 0: return EfxElement_UpdateCommonState(element, nodeContext, increment);
    case 2: return func_020337a0(element, nodeContext, increment);
    case 5: return func_02032cc0(element, nodeContext, increment);
    case 0xa2: return EfxElement_UpdateWithTransformedPosition(element, nodeContext, increment);
    case 0xd: return func_02040f58(element, nodeContext, increment);
    case 0xe: return func_020e7fe4(element, nodeContext, increment);
    case 0xd2: return func_0204a7b8(element, nodeContext, increment);
    case 0xd4: return func_020d1e5c(element, nodeContext, increment);
    case 0xd5: return func_020d66b8(element, nodeContext, increment);
    case 0xd6: return EfxElement_UpdateFog(element, nodeContext, increment);
    case 1: case 3: case 4: case 6: case 7: case 8: case 9: case 10: case 11: case 12: break;
    case 0xf: return func_020f0314(element, nodeContext, increment);
    case 0x10: return EfxElement_UpdateDualScreen3D(element, nodeContext, increment);
    }
    return 0;
}
