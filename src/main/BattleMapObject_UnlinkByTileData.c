#include "types.h"
extern u8 *Battle_GetContext(void);
extern void *func_020fadf0(void *);
extern s32 BattleMapObject_GetTileData(void *);
extern void *func_020fadf8(void *);
extern void BattleMapObject_UnlinkEntry(void *, void *);
void BattleMapObject_UnlinkByTileData(s32 a)
{
    s32 t;
    void *p = func_020fadf0(Battle_GetContext() + 0x328 + 0xc400);
    goto cond;
body:
    t = BattleMapObject_GetTileData(p);
    if (t == a) {
        BattleMapObject_UnlinkEntry(Battle_GetContext() + 0x328 + 0xc400, p);
        return;
    }
    p = func_020fadf8(p);
cond:
    if (p != 0) goto body;
}
