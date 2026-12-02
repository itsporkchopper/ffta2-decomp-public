#include "types.h"
extern u32 Unit_ResolveSpriteResource(u32 unit, s32 overrideFlag11);
extern s32 SpriteAnim_ResourceDisablesDirectionFlips(s32 resourceId);
extern BOOL Unit_UsesThreeByThreeFootprint(u32);
extern BOOL Unit_IsNeukhiaCore(u32);
extern BOOL Unit_UsesThreeByTwoFootprint(u32);
extern BOOL Unit_IsNeukhiaWisp(u32);
BOOL Unit_UsesFixedSpriteFacing(u32 unit)
{
    if (SpriteAnim_ResourceDisablesDirectionFlips(Unit_ResolveSpriteResource(unit, 0))) return 1;
    if (Unit_UsesThreeByThreeFootprint(unit)) return 1;
    if (Unit_IsNeukhiaCore(unit)) return 1;
    if (Unit_UsesThreeByTwoFootprint(unit)) return 1;
    return Unit_IsNeukhiaWisp(unit) != 0;
}
