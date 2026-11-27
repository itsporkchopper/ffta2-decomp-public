#include "types.h"
extern void *BattleMapObject_GetEntryListHead(void *);
extern void *BattleMapObject_GetNextEntry(void *);
extern void *BattleMapObject_GetTileData(void *);
extern u32 BattleMapObject_IsTileAuxPlaybackAllowed(void *);
extern void BattleMapObject_SetAuxPlaybackEnabled(void *, u32, u32);
void BattleMapObject_RefreshAuxPlayback(void *o)
{
    void *p = BattleMapObject_GetEntryListHead(o);
    goto cond;
body:
    BattleMapObject_SetAuxPlaybackEnabled(p, BattleMapObject_IsTileAuxPlaybackAllowed(BattleMapObject_GetTileData(p)), 0);
    p = BattleMapObject_GetNextEntry(p);
cond:
    if (p != 0) goto body;
}
