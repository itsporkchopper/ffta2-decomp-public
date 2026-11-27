#include "types.h"
typedef struct { u32 a : 4; u32 b : 4; } W;
extern void *func_020fadf8(void *);
extern W *BattleMapObject_GetTileData(void *);
void *BattleMapObject_FindNextEntryAtTile(void *o, u32 a, u32 b)
{
    void *p = func_020fadf8(o);
    goto cond;
body:
    {
        W *w = BattleMapObject_GetTileData(p);
        if (a == w->a && b == w->b) return p;
    }
    p = func_020fadf8(p);
cond:
    if (p != 0) goto body;
    return 0;
}
