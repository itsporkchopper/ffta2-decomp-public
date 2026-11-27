#include "types.h"
u32 BattleMapObject_NormalizeAuxPlaybackSelector(u32 v)
{
    switch (v) {
    case 0: break;
    case 1: return 1;
    case 2: return 2;
    case 3: return 3;
    case 4: return 4;
    }
    return 1;
}
