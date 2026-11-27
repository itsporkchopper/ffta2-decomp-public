#include "types.h"

u32 UnitActorManager_ResolveProjectionAnimationId(u32 a, u32 b)
{
    if (a != 1) return a;
    switch (b) {
    case 2:
        return 0x23;
    case 4:
        return 0x24;
    }
    return a;
}
