#include "types.h"
typedef struct { u32 a : 4; u32 b : 4; u32 c : 4; u32 d : 4; u32 e : 1; u32 f : 1; u32 g : 1; u32 h : 3; } W;
typedef struct { u32 f0, f4, f8, fc, f10; } E;
extern W *BattleMapObject_GetTileDataRecordPool(void);
W *BattleMapObject_FindFirstIndexedTileRecordInGroup(u32 idx)
{
    W *w = BattleMapObject_GetTileDataRecordPool();
    s32 i = 0;
    goto cond;
body:
    if (w->e != 0 && w->d == idx && w->h == 0) return w;
    i++;
    w++;
cond:
    if (i < 0x18) goto body;
    return 0;
}
