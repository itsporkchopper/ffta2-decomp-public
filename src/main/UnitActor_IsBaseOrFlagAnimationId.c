#include "types.h"

extern u32 Unit_IsFlagDrivenAnimationId(u16);

u32 UnitActor_IsBaseOrFlagAnimationId(u32 animationId)
{
    switch (animationId) {
    case 0: case 1: case 2: case 3: case 4: case 5:
    case 0x11:
        return 1;
    }
    return Unit_IsFlagDrivenAnimationId(animationId);
}
