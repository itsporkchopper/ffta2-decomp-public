#include "types.h"
typedef struct { u32 a : 4; u32 b : 4; u32 c : 4; u32 d : 4; u32 e : 1; u32 f : 1; u32 g : 1; u32 h : 3; } W;
typedef struct { u32 f0, f4, f8, fc, f10; } E;
extern E *func_020fae00(void *, u32, u32);
extern W *BattleMapObject_UnlinkEntry(void *, E *);
extern void BattleMapObject_TryClearTileData(W *);
void func_020fab0c(void *o, u32 b, u32 c)
{
    E *e = func_020fae00(o, b, c);
    goto cond;
body:
    BattleMapObject_TryClearTileData(BattleMapObject_UnlinkEntry(o, e));
    e = func_020fae00(o, b, c);
cond:
    if (e != 0) goto body;
}
