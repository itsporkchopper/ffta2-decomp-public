#include "types.h"
extern void *BattleMapObject_GetEntryListHead(void *);
extern void *BattleMapObject_GetNextEntry(void *);
extern u32 *BattleMapObject_GetTileData(void *);
void BattleMapObject_EnableAllTileAuxPlaybackOverrides(void *o)
{
    void *p = BattleMapObject_GetEntryListHead(o);
    goto cond;
body:
    *BattleMapObject_GetTileData(p) |= 0x20000;
    p = BattleMapObject_GetNextEntry(p);
cond:
    if (p != 0) goto body;
}
