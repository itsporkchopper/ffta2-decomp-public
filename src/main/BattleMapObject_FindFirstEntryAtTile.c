#include "types.h"
typedef struct { u32 a : 4; u32 b : 4; } W;
extern void *BattleMapObject_GetEntryListHead(void *);
extern W *BattleMapObject_GetTileData(void *);
extern void *BattleMapObject_FindNextEntryAtTile(void *, u32, u32);
void *BattleMapObject_FindFirstEntryAtTile(void *o, u32 a, u32 b)
{
    void *p = BattleMapObject_GetEntryListHead(o);
    W *w;
    if (p == 0) return 0;
    w = BattleMapObject_GetTileData(p);
    if (a == w->a && b == w->b) return p;
    return BattleMapObject_FindNextEntryAtTile(p, a, b);
}
