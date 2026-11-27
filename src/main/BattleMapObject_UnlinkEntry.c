#include "types.h"
typedef struct { u32 a : 4; u32 b : 4; u32 c : 4; u32 d : 4; u32 e : 1; u32 f : 1; u32 g : 1; u32 h : 3; } W;
typedef struct { u32 f0, f4, f8, fc, f10; } E;
typedef struct { u8 p[0x1e0]; void *f1e0; } O;
extern void *List_Remove(void *, E *);
extern void BattleMapObject_SetAuxPlaybackEnabled(E *, u32, u32);
extern W *BattleMapObject_GetTileData(E *);
W *BattleMapObject_UnlinkEntry(O *o, E *e)
{
    e->f8 = e->f8 - 1;
    o->f1e0 = List_Remove(o->f1e0, e);
    BattleMapObject_SetAuxPlaybackEnabled(e, 0, 0);
    return BattleMapObject_GetTileData(e);
}
