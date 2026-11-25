#include "types.h"

typedef struct { u8 pad[0x64]; u8 f64[8]; u32 f6c; u8 f70; u8 f71; } N;
typedef struct { u8 pad[0x1c]; u32 f1c; } Q;
typedef struct { u8 pad[0xc]; Q *f0c; u8 *f10; u8 *f14; } O;

extern s32 func_02045548(u32 v);
extern void Unit_GetTilePosition(u32 a, u8 *b, u8 *c);
extern u32 Unit_GetBattleSlotProperty(u32 a, u32 b);
extern s32 Dir_FromDelta(s32 a, s32 b);
extern void Dir_GetDelta(u32 a, s8 *b, s8 *c);
extern N *func_0207d27c(O *o, u32 v);
extern u32 UnitActor_FindByUnit(void *a, u32 b);
extern void UnitActor_QueuePairedFadeTransition(void *a, u32 b, u32 c, void *d, u32 e, u32 f, u32 g);

#pragma opt_propagation off
void BattleVisual_QueueActorRenderCopyTransition(O *o, u32 a, u32 b, u32 c, u32 flag, u8 dir) {
    struct { u8 c4[4]; s8 d[2]; } w;
    s32 r;
    N *n;
    u32 x, y;

    if (func_02045548((u16)o->f0c->f1c)) {
        Unit_GetTilePosition(a, &w.c4[3], &w.c4[2]);
        Unit_GetTilePosition(b, &w.c4[1], &w.c4[0]);
        w.c4[3] = Unit_GetBattleSlotProperty(a, 0x2e);
        w.c4[2] = Unit_GetBattleSlotProperty(a, 0x2f);
        w.d[1] = w.c4[3] - w.c4[1];
        w.d[0] = w.c4[2] - w.c4[0];
        r = Dir_FromDelta(w.d[1], w.d[0]);
    } else {
        Dir_GetDelta(dir, &w.d[1], &w.d[0]);
        w.d[1] *= -1;
        w.d[0] *= -1;
        r = Dir_FromDelta(w.d[1], w.d[0]);
    }
    n = func_0207d27c(o, c);
    if (n == 0) return;
    if (flag != 0) {
        if (n->f71 == 0) goto go;
        return;
    }
    if (n->f71 < 1) return;
go:
    n->f71 = ((volatile N *)n)->f71 + 1;
    x = UnitActor_FindByUnit(o->f14 + 0x1b8 + 0x9c00, b);
    y = UnitActor_FindByUnit(o->f14 + 0x1b8 + 0x9c00, c);
    UnitActor_QueuePairedFadeTransition(o->f14 + 0x1b8 + 0x9c00, x, y, n->f64, n->f70, r, flag);
}
