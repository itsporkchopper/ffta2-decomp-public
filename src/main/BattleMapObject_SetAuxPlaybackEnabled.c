#include "types.h"
typedef struct { u32 a : 4; u32 b : 4; u32 c : 4; u32 d : 4; u32 e : 1; u32 f : 1; u32 g : 1; u32 h : 3; } W;
typedef struct { u32 f0, f4, f8, fc, f10; } E;
typedef struct { u8 p[0x10]; s16 f10; } O;
extern W *BattleMapObject_GetTileData(void *);
extern u32 BattleMapObject_NormalizeAuxPlaybackSelector(u8);
extern s16 EfxAux_AppendTilePlaybackNode(u32, u8, u8);
extern void EfxAux_RemoveSharedPlaybackNodeByKey(s16);
void BattleMapObject_SetAuxPlaybackEnabled(O *o, u32 on, u32 set)
{
    if (on != 0) {
        if (o->f10 == 0) {
            u32 x = BattleMapObject_NormalizeAuxPlaybackSelector(BattleMapObject_GetTileData(o)->c);
            W *p = BattleMapObject_GetTileData(o);
            W *q = BattleMapObject_GetTileData(o);
            o->f10 = EfxAux_AppendTilePlaybackNode(x, p->a, q->b);
        }
    } else if (o->f10 != 0) {
        EfxAux_RemoveSharedPlaybackNodeByKey(o->f10);
        o->f10 = 0;
    }
    if (set != 0) {
        BattleMapObject_GetTileData(o)->f = on;
    }
}
