#include "types.h"
extern void *BattleMapObject_GetEntryListHead(void *);
extern void *BattleMapObject_GetNextEntry(void *);
extern void BattleMapObject_SetAuxPlaybackEnabled(void *, u32, u32);
void BattleMapObject_SetAllAuxPlaybackEnabled(void *o, u32 x)
{
    void *p = BattleMapObject_GetEntryListHead(o);
    goto cond;
body:
    BattleMapObject_SetAuxPlaybackEnabled(p, x, 1);
    p = BattleMapObject_GetNextEntry(p);
cond:
    if (p != 0) goto body;
}
