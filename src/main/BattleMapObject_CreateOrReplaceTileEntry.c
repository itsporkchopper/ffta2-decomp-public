#include "types.h"
typedef struct { u32 a : 4; u32 b : 4; u32 c : 4; u32 d : 4; u32 e : 1; u32 f : 1; u32 g : 1; u32 h : 3; u32 i : 2; u32 k : 8; } W;
typedef struct { u32 f0, f4, f8, fc, f10; } E;
extern void BattleMapObject_RemoveEntriesAtTile(void *, u32, u32);
extern void BattleMapObject_CountActiveEntriesByGroup(u8 *, u8 *, u8 *);
extern W *BattleMapObject_FindFirstIndexedTileRecordInGroup(u32);
extern E *BattleMapObject_FindEntryByKey(void *, W *);
extern W *BattleMapObject_UnlinkEntry(void *, E *);
extern void BattleMapObject_TryClearTileData(W *);
extern void BattleMapObject_ReindexGroupEntries(u32);
extern W *BattleMapObject_AcquireTileDataRecord(void);
extern E *BattleMapObject_CreateForTileData(void *, W *);
E *BattleMapObject_CreateOrReplaceTileEntry(void *o, u32 v, u32 a, u32 b, u32 flag)
{
    u8 n1, n2, x;
    W *w;
    W *e;
    u8 n;
    E *r;
    BattleMapObject_RemoveEntriesAtTile(o, a, b);
    BattleMapObject_CountActiveEntriesByGroup(&n1, &n2, &x);
    if (flag != 0) {
        if (n2 >= 8) {
            e = BattleMapObject_FindFirstIndexedTileRecordInGroup(2);
            BattleMapObject_UnlinkEntry(o, BattleMapObject_FindEntryByKey(o, e));
            BattleMapObject_TryClearTileData(e);
            BattleMapObject_ReindexGroupEntries(2);
        }
    } else {
        if (n1 >= 8) {
            e = BattleMapObject_FindFirstIndexedTileRecordInGroup(1);
            BattleMapObject_UnlinkEntry(o, BattleMapObject_FindEntryByKey(o, e));
            BattleMapObject_TryClearTileData(e);
            BattleMapObject_ReindexGroupEntries(1);
        }
    }
    BattleMapObject_CountActiveEntriesByGroup(&n1, &n2, &x);
    w = BattleMapObject_AcquireTileDataRecord();
    if (flag != 0) {
        w->d = 2;
        w->h = n2;
    } else {
        w->d = 1;
        w->h = n1;
    }
    w->a = a;
    w->b = b;
    w->c = (u8)v;
    w->f = 0;
    w->g = 0;
    w->k = 0;
    r = BattleMapObject_CreateForTileData(o, w);
    if (flag != 0) {
        BattleMapObject_ReindexGroupEntries(2);
    } else {
        BattleMapObject_ReindexGroupEntries(1);
    }
    return r;
}
