#include "types.h"
extern u8 *Battle_GetContext(void);
extern void *BattleMapObject_GetEntryListHead(void *);
extern s32 BattleMapObject_GetTileData(void *);
extern void *BattleMapObject_GetNextEntry(void *);
extern void BattleMapObject_UnlinkEntry(void *, void *);
void BattleMapObject_UnlinkByTileData(s32 a)
{
    s32 t;
    void *p = BattleMapObject_GetEntryListHead(Battle_GetContext() + 0x328 + 0xc400);
    goto cond;
body:
    t = BattleMapObject_GetTileData(p);
    if (t == a) {
        BattleMapObject_UnlinkEntry(Battle_GetContext() + 0x328 + 0xc400, p);
        return;
    }
    p = BattleMapObject_GetNextEntry(p);
cond:
    if (p != 0) goto body;
}
