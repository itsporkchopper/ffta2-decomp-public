#include "types.h"
typedef struct { u32 f0; } N;
typedef struct { u8 p[0x1e0]; N *f1e0; } O;
extern void BattleMapObject_UnlinkEntry(O *, N *);
extern void BattleMapObject_TryClearTileData(void);
extern void MI_CpuFill8(void *, u32, u32);
void BattleMapObject_ClearAllEntries(O *o)
{
    N *n = o->f1e0;
    N *nx;
    goto cond;
body:
    nx = (N *)n->f0;
    BattleMapObject_UnlinkEntry(o, n);
    BattleMapObject_TryClearTileData();
    n = nx;
cond:
    if (n != 0) goto body;
    MI_CpuFill8(o, 0, 0x1e4);
}
