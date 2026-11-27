#include "types.h"
typedef struct { u32 a : 4; u32 b : 4; u32 c : 4; u32 d : 4; u32 e : 1; u32 f : 1; u32 g : 1; u32 h : 3; } W;
typedef struct { u32 f0, f4, f8, fc, f10; } E;
extern E *BattleMapObject_FindFirstEntryAtTile(void *, u32, u32);
extern W *BattleMapObject_UnlinkEntry(void *, E *);
extern void BattleMapObject_TryClearTileData(W *);
void BattleMapObject_RemoveEntriesAtTile(void *o, u32 b, u32 c)
{
    E *e = BattleMapObject_FindFirstEntryAtTile(o, b, c);
    goto cond;
body:
    BattleMapObject_TryClearTileData(BattleMapObject_UnlinkEntry(o, e));
    e = BattleMapObject_FindFirstEntryAtTile(o, b, c);
cond:
    if (e != 0) goto body;
}
