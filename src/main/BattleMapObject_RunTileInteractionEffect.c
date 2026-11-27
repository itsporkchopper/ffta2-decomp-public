#include "types.h"
typedef struct { u32 a : 4; u32 b : 4; u32 c : 4; u32 d : 4; } W;
typedef struct { u32 f0, f4, f8; void (*fc)(u32); } D;
typedef struct { u32 f0, f4; } A;
typedef struct {
    u8 f0; u8 pad[3]; u8 *f4; u32 f8; u32 fc; void *f10; A *f14; void *f18; A *f1c;
    u8 f20; u8 f21; u8 pad2[2]; u8 f24[12];
} T;
extern s32 Unit_GetProperty(u32, s32);
extern W *BattleMapObject_GetTileData(u32);
extern void BattleMapObject_NormalizeAuxPlaybackSelector(u8);
extern u32 EfxAux_GetIndexedMagicResourceId(void);
extern u32 Efx_RequestMagicResource(u32, u32);
extern void Efx_WaitForHandleReadyOrAbsent(u32, D *);
extern void MI_CpuFill8(void *, u32, u32);
extern void BattleMapObject_ApplyTileInteractionUnitEffects(void);
extern u32 Unit_GetDirection(u32);
extern void EfxPool_ApplyDirectionFlags(void *, u32);
extern void EfxPool_CreateInstance(void *);
extern s32 Efx_IsHandleFinishedOrAbsent(u32);
extern u8 *Battle_GetContext(void);
extern s32 UnitActor_AreAllQueuesEmpty(void *);
extern s32 UnitActor_IsQueueEmptyByUnit(void *, u32);
extern s32 BattleVisual_IsActiveDisplayListEmptyOrAbsent(void);
void BattleMapObject_RunTileInteractionEffect(A *a, u32 b, u32 c, D *d)
{
    u8 loc;
    T t;
    u32 r4;
    s32 v;
    loc = Unit_GetProperty(a->f0, 2);
    BattleMapObject_NormalizeAuxPlaybackSelector(BattleMapObject_GetTileData(a->f4)->c);
    r4 = Efx_RequestMagicResource(EfxAux_GetIndexedMagicResourceId(), 1);
    Efx_WaitForHandleReadyOrAbsent(r4, d);
    MI_CpuFill8(&t, 0, 0x30);
    t.f0 = loc;
    t.f4 = &loc;
    t.f8 = 1;
    t.f20 = b;
    t.f10 = (void *)BattleMapObject_ApplyTileInteractionUnitEffects;
    t.fc = r4;
    t.f14 = a;
    t.f21 = c;
    t.f18 = (void *)BattleMapObject_ApplyTileInteractionUnitEffects;
    t.f1c = a;
    EfxPool_ApplyDirectionFlags(t.f24, Unit_GetDirection(a->f0));
    EfxPool_CreateInstance(&t);
loop:
    d->fc(1);
    if (Efx_IsHandleFinishedOrAbsent(r4) == 0) goto loop;
    if (Battle_GetContext() == 0) v = 1;
    else v = UnitActor_AreAllQueuesEmpty(Battle_GetContext() + 0x1b8 + 0x9c00);
    if (v == 0) goto loop;
loop2:
    d->fc(1);
    if (UnitActor_IsQueueEmptyByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, a->f0) == 0) goto loop2;
    if (BattleVisual_IsActiveDisplayListEmptyOrAbsent() == 0) goto loop2;
}
