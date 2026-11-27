#include "types.h"
typedef struct { u32 a : 4; u32 b : 4; u32 c : 4; u32 d : 4; u32 e : 1; u32 f : 1; u32 g : 1; u32 h : 3; } W;
typedef struct { u32 f0, f4, f8, fc, f10; } E;
typedef struct { u8 p[0x1e0]; void *f1e0; } O;
extern E *BattleMapObject_FindUnusedEntrySlot(void *);
extern void MI_CpuFill8(void *, u32, u32);
extern u32 BattleMapObject_IsTileAuxPlaybackAllowed(u32);
extern void BattleMapObject_SetAuxPlaybackEnabled(E *, u32, u32);
extern void *List_Prepend(void *, E *);
E *BattleMapObject_CreateForTileData(O *o, u32 k)
{
    E *e = BattleMapObject_FindUnusedEntrySlot(o);
    if (e == 0) return 0;
    MI_CpuFill8(e, 0, 0x14);
    e->fc = k;
    e->f8++;
    BattleMapObject_SetAuxPlaybackEnabled(e, BattleMapObject_IsTileAuxPlaybackAllowed(k), 0);
    o->f1e0 = List_Prepend(o->f1e0, e);
    return e;
}
