#include "types.h"
extern u32 BattleMapObject_NormalizeAuxPlaybackSelector(u32);
u32 BattleMapObject_NormalizeAuxPlaybackSelectorThunk(u32 v)
{
    return BattleMapObject_NormalizeAuxPlaybackSelector(v);
}
