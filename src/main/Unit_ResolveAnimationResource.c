#include "types.h"
extern s32 func_02058200(s32 a);
extern void Unit_ResolveSpriteResource(u32 o, s32 x);
extern void func_02062270(u32 o);
void Unit_ResolveAnimationResource(u32 o, s32 a, s32 b, s32 c)
{
    if (b == 0 || func_02058200(a) != 0) {
        Unit_ResolveSpriteResource(o, c);
        return;
    }
    func_02062270(o);
}
