#include "types.h"
typedef struct { u8 pad[0x3dd0]; u32 f3dd0; } G;
typedef struct { u8 pad[0xc]; void (*cb)(s32); } C;
extern G *Battle_GetContext(void);
extern u32 UnitActor_FindByUnit(u8 *g, u32 a);
extern void UnitActor_GetBattleSlotPosition(u32 t, u8 *a, u8 *b);
extern s32 Dir_FromDelta(s32 a, s32 b);
extern void UnitActor_QueueTurnByUnit(u32 a, s32 b, s32 c);
extern s32 UnitActor_IsQueueEmptyByUnit(u8 *g, u32 a);
extern void UnitActor_CopyDirectionAndPlacementToBattleSlot(u32 a);
extern u32 Unit_CreateGeneratedReplacementAtTile(u32 a, u32 b, u32 c, s32 d);
extern void UnitActor_GetOrCreateDefault(u8 *g, u32 a);
extern void UnitActor_SetVisibleByUnit(u32 a, s32 b);
extern s32 MenuGraphics_GetUnitStripState(void);
extern s32 MenuGraphics_AppendUnitResourceLoad(u32 a);
extern void BattleVisual_BeginPresentationContext(u8 *o, s32 a, C *c);
extern u32 BattleVisual_RequestUnitReplacementHideResource(void);
extern void Efx_WaitForHandleReadyOrAbsent(u32 a, C *c);
extern void EfxPool_CreateInstanceFromHandleThunk(u32 a);
extern void EfxPool_StartSequenceWithUnitPropertyByte(u32 a, u32 b);
extern s32 BattleVisual_IsUnitReplacementSequenceActive(u32 a);
extern void BattleVisual_RequestUnitReplacementEfxRelease(u32 a);
extern void UnitActor_Release(u8 *g, u32 a);
extern void Unit_RemoveFromBattle(u32 a);
extern void BattleVisual_EndPresentationContext(u8 *o, C *c, s32 a, s32 b, s32 d);
u32 BattleVisual_ReplaceUnitWithGeneratedUnit(u8 *o, C *c, u32 r6, u32 r4)
{
    u8 d7, d6, d5, d4;
    u32 r5;
    u32 t;
    t = UnitActor_FindByUnit(o + 0x9db8, r6);
    UnitActor_GetBattleSlotPosition(t, &d7, &d6);
    t = UnitActor_FindByUnit(o + 0x9db8, r4);
    UnitActor_GetBattleSlotPosition(t, &d5, &d4);
    t = Dir_FromDelta((s8)(d7 - d5), (s8)(d6 - d4));
    UnitActor_QueueTurnByUnit(r4, t, 4);
    goto c1;
b1:
    c->cb(1);
c1:
    if (UnitActor_IsQueueEmptyByUnit((u8 *)Battle_GetContext() + 0x9db8, r4) == 0) goto b1;
    UnitActor_CopyDirectionAndPlacementToBattleSlot(r4);
    t = Dir_FromDelta((s8)(d5 - d7), (s8)(d4 - d6));
    r5 = Unit_CreateGeneratedReplacementAtTile(r4, d7, d6, t);
    UnitActor_GetOrCreateDefault((u8 *)Battle_GetContext() + 0x9db8, r5);
    UnitActor_SetVisibleByUnit(r5, 0);
    goto c2;
b2:
    c->cb(1);
c2:
    if (Battle_GetContext()->f3dd0 != 0) goto b2;
    if (UnitActor_IsQueueEmptyByUnit((u8 *)Battle_GetContext() + 0x9db8, r5) == 0) goto b2;
    goto c3;
b3:
    c->cb(1);
c3:
    if (MenuGraphics_GetUnitStripState() != 1) goto b3;
    goto c4;
b4:
    c->cb(1);
c4:
    if (MenuGraphics_AppendUnitResourceLoad(r5) == 0) goto b4;
    BattleVisual_BeginPresentationContext(o, 0, c);
    r4 = BattleVisual_RequestUnitReplacementHideResource();
    Efx_WaitForHandleReadyOrAbsent(r4, c);
    EfxPool_CreateInstanceFromHandleThunk(r4);
    EfxPool_StartSequenceWithUnitPropertyByte(r4, r5);
    c->cb(8);
    UnitActor_SetVisibleByUnit(r5, 1);
    UnitActor_SetVisibleByUnit(r6, 0);
    do {
        c->cb(1);
    } while (BattleVisual_IsUnitReplacementSequenceActive(r4) != 0);
    BattleVisual_RequestUnitReplacementEfxRelease(r4);
    t = UnitActor_FindByUnit((u8 *)Battle_GetContext() + 0x9db8, r6);
    UnitActor_Release(o + 0x9db8, t);
    Unit_RemoveFromBattle(r6);
    BattleVisual_EndPresentationContext(o, c, 0, 0, 0);
    return r5;
}
