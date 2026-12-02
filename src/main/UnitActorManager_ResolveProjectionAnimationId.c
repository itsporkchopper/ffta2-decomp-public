#include "types.h"

u32 UnitActorManager_ResolveProjectionAnimationId(u32 animationId, u32 projectionIndex)
{
    if (animationId != 1) return animationId;
    switch (projectionIndex) {
    case 2:
        return 0x23;
    case 4:
        return 0x24;
    }
    return animationId;
}
