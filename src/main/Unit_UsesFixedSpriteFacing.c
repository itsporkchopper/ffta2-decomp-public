#include "types.h"
extern void Unit_ResolveSpriteResource(u32, u32);
extern BOOL SpriteAnim_ResourceDisablesDirectionFlips(void);
extern BOOL func_02065fb4(u32);
extern BOOL func_02065ea8(u32);
extern BOOL func_02065d94(u32);
extern BOOL func_02065ec4(u32);
BOOL Unit_UsesFixedSpriteFacing(u32 a)
{
    Unit_ResolveSpriteResource(a, 0);
    if (SpriteAnim_ResourceDisablesDirectionFlips()) return 1;
    if (func_02065fb4(a)) return 1;
    if (func_02065ea8(a)) return 1;
    if (func_02065d94(a)) return 1;
    return func_02065ec4(a) != 0;
}
