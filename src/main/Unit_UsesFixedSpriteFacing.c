#include "types.h"
extern void Unit_ResolveSpriteResource(u32, u32);
extern BOOL SpriteAnim_ResourceDisablesDirectionFlips(void);
extern BOOL Unit_UsesThreeByThreeFootprint(u32);
extern BOOL Unit_IsType89(u32);
extern BOOL Unit_UsesThreeByTwoFootprint(u32);
extern BOOL Unit_IsType8A(u32);
BOOL Unit_UsesFixedSpriteFacing(u32 a)
{
    Unit_ResolveSpriteResource(a, 0);
    if (SpriteAnim_ResourceDisablesDirectionFlips()) return 1;
    if (Unit_UsesThreeByThreeFootprint(a)) return 1;
    if (Unit_IsType89(a)) return 1;
    if (Unit_UsesThreeByTwoFootprint(a)) return 1;
    return Unit_IsType8A(a) != 0;
}
