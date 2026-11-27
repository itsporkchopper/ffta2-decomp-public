#include "types.h"
extern void *func_020fadf0(void *);
extern void *func_020fadf8(void *);
extern void *BattleMapObject_GetTileData(void *);
extern u32 func_020fad24(void *);
extern void BattleMapObject_SetAuxPlaybackEnabled(void *, u32, u32);
void BattleMapObject_RefreshAuxPlayback(void *o)
{
    void *p = func_020fadf0(o);
    goto cond;
body:
    BattleMapObject_SetAuxPlaybackEnabled(p, func_020fad24(BattleMapObject_GetTileData(p)), 0);
    p = func_020fadf8(p);
cond:
    if (p != 0) goto body;
}
