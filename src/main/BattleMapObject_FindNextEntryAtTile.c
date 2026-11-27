#include "types.h"
typedef struct { u32 a : 4; u32 b : 4; } W;
extern void *BattleMapObject_GetNextEntry(void *);
extern W *BattleMapObject_GetTileData(void *);
void *BattleMapObject_FindNextEntryAtTile(void *o, u32 a, u32 b)
{
    void *p = BattleMapObject_GetNextEntry(o);
    goto cond;
body:
    {
        W *w = BattleMapObject_GetTileData(p);
        if (a == w->a && b == w->b) return p;
    }
    p = BattleMapObject_GetNextEntry(p);
cond:
    if (p != 0) goto body;
    return 0;
}
