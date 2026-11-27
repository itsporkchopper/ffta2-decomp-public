#include "types.h"
typedef struct {
    u8 x, y;
    u16 b0 : 1; u16 b1 : 1; u16 b2 : 1; u16 kind : 5;
    u16 b8 : 1; u16 b9 : 1; u16 b10 : 1; u16 b11 : 1; u16 b12 : 1; u16 b13 : 1; u16 b14 : 1; u16 b15 : 1;
    u32 f4; u32 f8; u32 fc; u32 f10;
    u8 f14; u8 pad15[3]; union { u32 word; u16 half; } t18;
} A;
typedef struct {
    u8 pad0[0x10]; A a;
    u16 f2c; u16 f2e; u16 f30; u16 f32; u8 f34; u8 f35; u16 f36; u32 f38;
} E;
typedef struct {
    u8 pad0[0x10]; u32 f10; u32 f14; u16 f18;
    u8 n : 4; u8 n_hi : 4; u8 dir : 4; u8 b4 : 1; u8 b5 : 1; u8 b6 : 1; u8 b7 : 1;
    u32 body[17];
    union {
        struct { u32 f0; u16 f4; u16 f6; u16 f8; u16 fa; u8 pad[0x2c]; } el[5];
        struct { u8 pad[0x114]; u8 f174; u8 f175; u8 pad176[2]; } tail;
    } u;
    u8 f178; u8 f179;
} R;
typedef struct {
    u32 a; u32 b; u32 c; u16 h0; u16 h1; u8 b0, b1; s8 b2, b3; s32 k;
    u32 f0 : 1; u32 f1 : 1; u32 f2 : 1; u32 f3 : 1; u32 f4 : 1; u32 f5 : 1; u32 f6 : 1; u32 f7 : 1; u32 f8 : 1;
} L;
typedef struct { u32 f0; u32 f4; u32 f8; u8 pad[0x20]; } Rs;
typedef struct { u8 pad[0x20]; u32 pad0 : 1; u32 b1 : 1; u32 pad2 : 5; u32 b7 : 1; u32 pad8 : 3; u32 b11 : 1; u32 pad12 : 9; u32 b21 : 1; } Rec;
typedef struct { u32 pad; u32 f4; u32 f8; u32 fc; u32 f10; } Item;
typedef struct { u32 w[17]; } B44;
typedef struct { u32 w[4]; } B16;
typedef struct { u8 pad[0xc]; u32 f0c; } O8;

extern void MI_CpuFill8(void *, u32, u32);
extern E *Battle_AppendActionResultNode(u32);
extern void Unit_SetFlag(u32, u32, u32);
extern void func_020709c0(u8 *, u32, s32, s32, s32, u16);
extern u32 Unit_GetBattleSlotProperty(u32, s32);
extern u32 Unit_GetProperty(u32, u32);
extern u8 Dir_FromDelta(s32, s32);
extern void Unit_SetBattleDirectionIfAllowed(u32, s32);
extern u16 Unit_GetNthWeapon(u32, s32);
extern s32 func_02045c74(u32, u32, u32);
extern u16 Unit_GetStateAnimationId(u32);
extern u16 Ability_GetInventoryItemId(u32);
extern void Inventory_AdjustQuantity(u32, s32);
extern void SaveData_AdjustBoundedIntCounter(s32);
extern s32 Battle_CollectUnitFootprintTargetTiles(void *, u32, s32, s32, s32);
extern s32 Battle_BuildAbilityTileList(void *, u32, u32, u32, u32, s32, s32, s32, s32);
extern u32 Battle_GetPreviousActionResultNode(u32, E *);
extern s32 Battle_CountActionUnitEntries(u32);
extern u8 *Mem_AllocHeap5(s32);
extern Item *Battle_GetActionUnitEntryByIndex(u32, s32);
extern s32 func_02047068(u16);
extern void Dir_ShufflePositions(u8 *, s32);
extern s32 Battle_FindEligibleAbilityTargetTile(u32, u8 *, u8 *, s32, u8 *, u16);
extern s32 func_02048cf4(u16);
extern u32 Unit_FindAtTile(u32, u32);
extern s32 Battle_GetAbilityTargetResultClass(u8 *, u32, u32, u32);
extern s32 Battle_ApplyAbilityResourceCost(u8 *, A *, E *, s32, s32);
extern s32 Battle_CalculateAbilityEffectResults(Rs *, L *);
extern void Battle_AppendResultNotifications(u32, Rs *, s32, u32, u32);
extern void Mem_Free(void *);
extern u16 func_02077008(void);
extern s32 func_02048ca8(u16);
extern u32 BattleMapObject_SelectTileItemAndRequestInventoryIncrement(u8 *, u32, u32, u32);
extern void Battle_ApplyTemporaryUnitPositionOverrides(u8 *, void *, u32, u8 *, s32, u32);
extern void Battle_ReleaseActionResultNode(u32, E *);
extern s32 abs(s32);
extern s32 Battle_FindFirstResultUnitSlot(u32, void *);
extern s32 Battle_FindNextResultUnitSlot(u32, s32, void *);
extern u32 Battle_GetUnitTableEntry(s32);
extern s32 Unit_FootprintContainsTile(u32, u32, u8, u8, u8);
extern s32 func_0207620c(E *, u32);
extern s32 func_02048c08(u32, u32);
extern void BattleVisual_TryBuildItemArcBetweenUnits(u32, u32, u32, void *);
extern u32 Battle_FindPositionOverrideOriginalUnit(void *, u32);
extern s32 func_020635a4(u32);
extern s32 func_020634c8(u32);
extern u32 func_02062df8(u32, u32);
extern u32 func_02062e9c(u32, u32);
extern s32 func_020621f8(u32);
extern s32 Unit_TestFlagSafe(u32, s32);
extern s32 Battle_CheckReactionAbilityFromUnitFlags(u32, u32, u32, u32, s8, s8, u16, u16 *);
extern s32 func_020763e4(Rs *, s32);
extern s32 func_02076354(Rs *, s32);
extern s32 func_0207631c(Rs *, s32);
extern s32 func_020763d4(Rs *, s32);
extern s32 func_020774ec(Rs *, s32);
extern s32 func_020763f4(Rs *, s32);
extern s32 func_020763c4(Rs *, s32);
extern void func_02066fa8(u32, u32);
extern R *Battle_AppendUnitResultNode(E *, u32, u32);
extern s32 func_02062228(u32, u32);
extern Rec *AbilityData_GetRecord(u32);
extern void func_02067030(u32);
extern void func_020670a8(u32);
extern void func_02067010(u32);
extern void BattleResult_BuildUnitPresentation(u8 *, void *, Rs *, s32, u32, u32, u32, u32, u32, u32, u32, u32, u32, void *, u32);
extern s32 func_02071be8(Rs *, s32);
extern s32 BattleResult_GetOutcomeFlags(Rs *, s32);
extern s32 func_02076274(Rs *, s32);
extern s32 func_020762ac(Rs *, s32);
extern s32 func_020762e4(Rs *, s32);
extern s32 Battle_FindTraversableTileBeyondUnit(u32, u32, u8 *, u8 *);
extern void Battle_ChooseRandomTraversableDestination(u32, u32, u32, u8 *, u8 *);
extern void Battle_FindNearbyTraversableUnitDestination(u32, u32, u32, u32, u8 *, u8 *);
extern void Battle_QueueUnitTileInteractions(u8 *, void *, u32);
extern R *Battle_ResolveSelfAbilityEffects(Rs *, u32, u8 *, A *, E *, u8, u8, u8, u8, s32, s32, void *);
extern s32 BattleResult_HasNonemptyUnitPresentations(R *);
extern s32 Battle_TryDisplaceUnitAndApplyHeightChangeEffects(u8 *, u8, u8, u32, u32, u32, R *, void *, s32, u32, s32, s32, void *);
extern void Battle_AppendUnitStateChangeRecord(u32, s32, s32, s32, s32, s32, s32, void *);
extern s32 func_02048da8(u16);
extern s32 func_02072d30(u16);
extern s32 BattleResult_SumPresentationValueChanges(R *, s16 *);
extern s32 Unit_TestFlag(u32, s32);
extern void Battle_QueueUnitFollowupAction(void *, u32, u32, u32, u32, u32, s32);
extern void func_02076080(R *, u32);
extern void Dir_GetDelta(u32, u8 *, u8 *);
extern u8 *Mem_AllocHeap5Tail(u32);
extern u32 List_Append(u32, void *);
extern s32 func_020470b4(u16);
extern u32 Dir_FindConfiguredPositionGroup(u8 *);
extern u32 Dir_GetConfiguredPositionGroupFlagId(u32);
extern void SaveData_SetFlag(u32, s32);
extern s32 func_02047104(u16);
extern s32 Battle_HasUnitPlacementCapacity(s32);
extern u8 Battle_GetDirectionToFilteredUnitCentroid(s32, u32, u32);
extern s32 EventScript_ResolvePlacementTemplateIndex(s32);
extern s32 Unit_FindOrCreateFromEventTemplate(u32, u32, u32, u32, s32);
extern void Battle_SetUnitReadinessToOneHundred(s32);
extern s32 MenuGraphics_AppendUnitResourceLoad(s32);
extern void UnitActor_SetVisibleByUnit(s32, s32);
extern void UnitActor_SetAlphaByUnit(s32, s32);
extern s32 func_02047518(u16);
extern s32 UnitList_CollectUnitsWithUnsetTilePosition(u32 *, s32);
extern s32 func_020474c0(u16);
extern void func_02090140(u8 *, u8 *);
extern s32 Battle_CollectUnitCenteredDiamondTiles(u32, u8 *);
extern s32 Battle_SelectUnitsForFreeTiles(u32 *, s32, u8 *, s32);
extern s32 Unit_IsTileTraversable(u32, s32, s32);
extern u32 Rand_NextU32(u32);
extern u32 UnitActor_GetOrCreateDefault(u8 *, u32);
extern void UnitActor_SetAlpha(u32, u32);
extern s32 UnitActor_IsQueueEmptyByUnit(u8 *, u32);
extern u8 *Battle_GetContext(void);
extern s32 func_020ec1ac(u8 *, u32);
extern s32 func_02048e08(u16);
extern void Battle_RestoreTemporaryUnitPositions(void *);
extern void Battle_MoveDisplacementMarksToFinalUnitResults(E *);
extern s32 Battle_ProcessQueuedUnitTileInteractions(u32, u8 *, void *, s32);

#pragma opt_lifetimes off
#pragma opt_propagation off
#pragma opt_loop_invariants off
#pragma opt_strength_reduction off
static inline s32 flg(u32 h, u32 m)
{
    return (Unit_GetProperty(h, 8) & m) != 0;
}

#define G32(o) (*(u32 *)(g + (o)))
#define G8(o) (*(u8 *)(g + (o)))

u32 Battle_ResolveActionResults(u32 p0, u8 *g0, A *d0, u32 a3, u8 p4, u8 p5, u16 p6, s32 p7, void *p8, s32 p9, s32 p10, s32 p11, s32 p12, s32 p13)
{
    E *e;
    R *r;
    u32 r6;
    s32 r7;
    s32 k3;
    u16 id;
    A *d = d0;
    Rs *res;
    u8 *g = g0;
    Rs res3b4[4];
    s32 r5;
    u8 wk308[0xac];
    B44 buf2c4;
    Rs res214[4];
    u8 buf208[12];
    L d1ec;
    L d1d0;
    u32 tl[12];
    L d184;
    L d168;
    L d14c;
    typedef struct { u8 x, y; } Pt;
    struct { u8 q134; u8 q135; s8 q136; s8 q137; u8 q138; u8 q139; u8 q13a; u8 q13b; s16 q13c; u16 q13e; u16 q140; u16 pad142; s32 q144; s32 q148; } q;
    Rec *scc; u8 *sc8; u8 *sc4; R *sc0;
    s32 sbc; s32 sb8; s32 sb4; s32 sb0; s32 sac; s32 sa8; s32 sa4; s32 sa0;
    u32 s9c; R *s98; s32 s94; s32 s90; u32 s8c; u32 s88; u32 s84; s32 s80; u8 x7c; u8 y78;
    s32 s74; s32 s70; s32 s6c; s32 s68; s32 s64; u32 s60; s32 s5c; s32 s58;
    s32 s54; u8 *s50; u32 s4c; u16 s48; u32 s44; s32 s40; s32 s3c; s32 s38; s32 s34;
    s32 i;
    u32 cnt;

    MI_CpuFill8(wk308, 0, 0xac);
    s9c = 0;
    s98 = 0;
    e = Battle_AppendActionResultNode(p0);
    e->f30 = p6;
    e->f2c = 0;
    if (d->b12) e->f2c |= 0x40;
    e->f35 = 0;
    if (p7 == 0 && a3 != 0) Unit_SetFlag(a3, 0xe, 0);
    func_020709c0(g, a3, d->b13, p9, p13, (u16)d->fc);
    if (p9 != 0) e->f2c |= 1;
    if (p11 != 0) e->f2c |= 4;
    e->a = *d;
    if (d->f8 == 0) {
        e->f38 = a3;
    } else {
        s32 hx;
        s32 hy;
        e->f38 = d->f8;
        hx = (u8)Unit_GetBattleSlotProperty(e->f38, 0x2e);
        hy = (u8)Unit_GetBattleSlotProperty(e->f38, 0x2f);
        Unit_SetBattleDirectionIfAllowed(a3, Dir_FromDelta((s8)((s8)hx - (s8)p4), (s8)((s8)hy - (s8)p5)));
        p4 = hx;
        p5 = hy;
    }
    e->f2e = Unit_GetNthWeapon(e->f38, 0);
    if (func_02045c74(a3, (u16)d->fc, e->f2e) != 0) e->f2c |= 0x20;
    e->f32 = Unit_GetStateAnimationId(e->f38);
    if (p7 == 0 && !flg(e->f38, 0x10)) {
        u32 hh = e->f38;
        s32 f6 = 0;
        s32 f7 = 0;
        if (!flg(hh, 1)) {
            if (!flg(hh, 4)) f7 = 1;
        }
        if (f7 != 0) {
            if (!flg(hh, 0x20)) f6 = 1;
        }
        if (f6 != 0) {
            if (Ability_GetInventoryItemId(d->fc) != 0) {
                Inventory_AdjustQuantity(Ability_GetInventoryItemId(d->fc), -1);
            } else if (d->f14 == 6) {
                Inventory_AdjustQuantity(d->t18.half, -1);
            }
            if (d->f14 == 7) SaveData_AdjustBoundedIntCounter(-(s32)d->t18.word);
        }
    }
    r5 = d->x;
    r6 = d->y;
    if (d->kind == 0xc || flg(e->f38, 0x20) || d->b11) {
        e->f35 = 5;
        e->f34 = Unit_GetBattleSlotProperty(e->f38, 0x30);
        if (d->b11) e->f35 = 6;
    } else {
        if (d->kind != 0) {
            if (Battle_CollectUnitFootprintTargetTiles(buf208, e->f38, p4, p5, d->kind) != 0) {
                r5 = buf208[0];
                r6 = buf208[1];
            }
        }
    }
    if (r5 == p4 && r6 == p5) {
        e->f34 = Unit_GetBattleSlotProperty(e->f38, 0x30);
    } else {
        e->f34 = Dir_FromDelta((s16)(r5 - p4), (s16)(r6 - p5));
    }
    if (p7 == 0) Unit_SetBattleDirectionIfAllowed(e->f38, e->f34);
    sac = 0;
    if (p13 != 0) {
        e->f35 = 7;
        e->a.fc = 0x31f;
        e->a.f10 = sac;
        sac = 1;
    }
    id = (u16)e->a.fc;
    scc = AbilityData_GetRecord(id);
    if ((d->kind == 4 && Battle_GetPreviousActionResultNode(p0, e) != 0) || d->b10) {
        sbc = Battle_CountActionUnitEntries(Battle_GetPreviousActionResultNode(p0, e));
        sac = 1;
    } else if (d->kind != 0 && d->kind != 0xc) {
        sbc = Battle_CollectUnitFootprintTargetTiles(0, e->f38, p4, p5, d->kind);
    } else {
        sbc = Battle_BuildAbilityTileList(0, e->f38, e->f2e, (u16)d->fc, (d->b11 ? 0x20 : 0) | 1, p4, p5, (s8)e->a.x, (s8)e->a.y);
    }
    sc8 = Mem_AllocHeap5(sbc << 1);
    if ((d->kind == 4 && Battle_GetPreviousActionResultNode(p0, e) != 0) || d->b10) {
        s44 = Battle_GetPreviousActionResultNode(p0, e);
        i = 0;
        goto c77b14;
    b77ad4:
        {
            Item *it = Battle_GetActionUnitEntryByIndex(s44, i);
            ((Pt *)sc8)[i].x = Unit_GetBattleSlotProperty(it->f10, 0x2e);
            ((Pt *)sc8)[i].y = Unit_GetBattleSlotProperty(it->f10, 0x2f);
        }
        i++;
    c77b14:
        if (i < sbc) goto b77ad4;
    } else if (d->kind != 0 && d->kind != 0xc) {
        Battle_CollectUnitFootprintTargetTiles(sc8, e->f38, p4, p5, d->kind);
    } else {
        Battle_BuildAbilityTileList(sc8, e->f38, e->f2e, (u16)d->fc, (d->b11 ? 0x20 : 0) | 1, p4, p5, (s8)e->a.x, (s8)e->a.y);
    }
    if (func_02047068((u16)d->fc) != 0) {
        Dir_ShufflePositions(sc8, sbc);
        sbc = Battle_FindEligibleAbilityTargetTile(e->f38, sc8, sc8, sbc, g, (u16)d->fc);
    }
    if (p10 != 0) {
        if (sbc > 0) sbc = 1;
    } else if (p7 == 0 && func_02048cf4((u16)d->fc) != 0) {
        Dir_ShufflePositions(sc8, sbc);
        r5 = 0;
        goto c77ca8;
    b77c50:
        {
            u32 t = Unit_FindAtTile(((Pt *)sc8)[r5].x, ((Pt *)sc8)[r5].y);
            if (t != 0 && Battle_GetAbilityTargetResultClass(g, id, e->f38, t) != 0) {
                *(Pt *)sc8 = ((Pt *)sc8)[r5];
                goto d77cb4;
            }
        }
        r5++;
    c77ca8:
        if (r5 < sbc) goto b77c50;
    d77cb4:
        sbc = 1;
    }
    sb0 = 0;
    sc4 = sc8;
    if (d->kind == 4) {
        s44 = Battle_GetPreviousActionResultNode(p0, e);
    } else if (p13 == 0) {
        s44 = sb0;
    } else {
        s44 = Battle_GetPreviousActionResultNode(p0, e);
    }
    if (Battle_GetAbilityTargetResultClass(g, (u16)d->fc, a3, 0) == 3) {
        u16 fcid;
        u32 hh;
        s32 vx;
        s32 vy;
        s32 j;
        Battle_ApplyAbilityResourceCost(g, d, e, p13, p7);
        fcid = (u16)e->a.fc;
        vy = e->a.y;
        vx = e->a.x;
        hh = e->f38;
        MI_CpuFill8(&d184, 0, 0x1c);
        d184.b = hh;
        d184.b0 = p4;
        d184.b1 = p5;
        d184.b2 = vx;
        d184.b3 = vy;
        d184.k = p12;
        d184.c = 0;
        d184.f0 = p7;
        d184.f1 = 1;
        d184.f2 = 0;
        d184.f3 = 0;
        d184.f4 = 0;
        d184.a = (u32)g;
        d184.h0 = fcid;
        d184.h1 = fcid;
        cnt = Battle_CalculateAbilityEffectResults(res3b4, &d184);
        e->f35 = 0xb;
        j = 0;
        goto c77e38;
    b77e14:
        if (res3b4[j].f0 & 0x40000) {
            e->f36 = res3b4[j].f8 | (G32(0xc4f0) << 8);
        }
        j++;
    c77e38:
        if (j < (s32)cnt) goto b77e14;
        Battle_AppendResultNotifications(p0, res3b4, cnt, e->f38, 0);
        Mem_Free(sc8);
        return 0;
    }
    if (e->a.fc == 0x15f) {
        e->f36 = func_02077008();
        e->f2c |= 0x10;
        id = e->f36;
    }
    if (func_02048ca8((u16)e->a.fc) != 0) {
        MI_CpuFill8(res3b4, 0, 0xb0);
        Battle_ApplyAbilityResourceCost(g, d, e, p13, p7);
        res3b4[0].f8 = BattleMapObject_SelectTileItemAndRequestInventoryIncrement(g + 0xc728, d->x, d->y, e->f38);
        res3b4[0].f0 = 0x40;
        Battle_AppendResultNotifications(p0, res3b4, 1, e->f38, 0);
        e->f35 = 0xa;
        Mem_Free(sc8);
        return 0;
    }
    if (d->kind == 0 && scc->b11 != 0) {
        Battle_ApplyTemporaryUnitPositionOverrides(g, wk308, e->f38, sc8, sbc, id);
    }
    s90 = Battle_ApplyAbilityResourceCost(g, d, e, p13, p7);
    if (s90 < 0) {
        Battle_ReleaseActionResultNode(p0, e);
        Mem_Free(sc8);
        return 0;
    }
    sa0 = (s16)abs(s90 - Unit_GetProperty(e->f38, 0x1f));
    sb8 = 0;
    goto c79aa0;
b77ff8:
    sa8 = 0;
    r6 = -1;
    s84 = 0;
    sb4 = Battle_FindFirstResultUnitSlot(s44, wk308);
    res = res3b4;
    goto c79a70;
b780e8:
    r5 = 0;
    if (s84 == 0) {
        r6 = Battle_GetUnitTableEntry(sb4);
        if (flg(r6, 0x20)) goto n79a58;
        if (r6 == e->f38 && p13 == 0 && !d->b11 && func_02045c74(e->f38, (u16)d->fc, e->f2e) == 0
             && scc->b1 == 0 && p10 == 0 && !d->b8 && !d->b15) goto n79a58;
        x7c = (u8)Unit_GetBattleSlotProperty(r6, 0x2e);
        y78 = (u8)Unit_GetBattleSlotProperty(r6, 0x2f);
        if (Unit_FootprintContainsTile(r6, x7c, y78, sc4[0], sc4[1]) == 0) goto n79a58;
        if (func_0207620c(e, r6) != 0) goto n79a58;
    } else {
        sb4 = r6;
        r6 = s84;
        s84 = r5;
        r5 = 1;
        x7c = (u8)Unit_GetBattleSlotProperty(r6, 0x2e);
        y78 = (u8)Unit_GetBattleSlotProperty(r6, 0x2f);
    }
    sa4 = 0;
    s74 = func_02048c08(e->f2e, id);
    if (p13 != 0 || d->kind != 0) s74 = 0;
    if (s74 != 0) {
        BattleVisual_TryBuildItemArcBetweenUnits(e->f38, r6, e->f2e, &buf2c4);
        r6 = buf2c4.w[14];
    } else {
        MI_CpuFill8(&buf2c4, 0, 0x44);
    }
    s60 = Battle_FindPositionOverrideOriginalUnit(wk308, r6);
    s68 = 0;
    if (d->b1 == 0 && r5 == 0 && scc->b7 != 0 && func_020635a4(r6) != 0 && func_020634c8(e->f38) == 0) {
        s68 = 1;
        s84 = e->f38;
    }
    s8c = func_02062df8(r6, id);
    s88 = func_02062e9c(r6, id);
    G8(0xc937) = 0;
    if (d->kind == 4 && d->b2 == 0) {
        if (Unit_GetNthWeapon(e->f38, 1) != 0) G8(0xc937) = 1;
    }
    s38 = func_020621f8(r6);
    s34 = Unit_TestFlagSafe(r6, 2);
    s64 = 0;
    MI_CpuFill8(res, 0, 0xb0);
    s70 = 0;
    if (r6 == 0) {
        r7 = 0;
        goto l78690;
    }
    r7 = 0;
    if (s60 != 0) {
        if (Battle_GetAbilityTargetResultClass(g, id, e->f38, s60) == 0) goto n79a58;
    }
    s5c = Battle_GetAbilityTargetResultClass(g, id, e->f38, r6);
    if (s68 != 0) {
        if (s5c == 0) {
            s84 = 0;
            goto n79a58;
        }
    }
    if (s68 == 0) {
        u32 hh;
        s8 sy;
        s8 sx;
        if (d->b8 != 0 || s60 != 0 || d->b15) s40 = 1;
        else s40 = 0;
        hh = e->f38;
        MI_CpuFill8(&d1ec, 0, 0x1c);
        d1ec.b = hh;
        d1ec.a = (u32)g;
        d1ec.c = r6;
        d1ec.h0 = id;
        d1ec.b0 = p4;
        d1ec.b1 = p5;
        d1ec.k = p12;
        d1ec.b2 = sx = x7c;
        d1ec.b3 = sy = y78;
        d1ec.f0 = p7;
        d1ec.f1 = (s60 == 0 && p9 == 0) ? 1 : 0;
        d1ec.f2 = 0;
        d1ec.f3 = (s5c == 2 || sac != 0) ? 1 : 0;
        d1ec.h1 = id;
        d1ec.f4 = s40;
        d1ec.f6 = d->b8;
        d1ec.f7 = d->b14;
        d1ec.f8 = (u8)p13;
        if (p9 != 0) d1ec.f5 = 1;
        s94 = Battle_CheckReactionAbilityFromUnitFlags(e->f38, r6, p4, p5, sx, sy, id, &q.q140);
        r7 = Battle_CalculateAbilityEffectResults(res, &d1ec);
        sa4 |= func_020763e4(res, r7);
        if (r7 == 0) {
            if (s60 != 0) {
                r7 = 1;
                MI_CpuFill8(res, 0, 0xb0);
            } else {
                if ((sac != 0 || r5 != 0) == 0) goto n79a58;
                d1ec.f3 = 1;
                r7 = Battle_CalculateAbilityEffectResults(res, &d1ec);
                sa4 |= func_020763e4(res, r7);
            }
        }
    }
l78690:
    if (func_02076354(res, r7) != 0) s70 = 1;
    if (func_0207631c(res, r7) != 0) s6c = 1;
    if (func_020763d4(res, r7) != 0) s64 = 1;
    sa8 |= func_020774ec(res, r7);
    s80 = d->b9;
    if (p9 != 0 && p6 == 0x349) goto l78730;
    if (func_020763f4(res, r7) == 0) goto l78744;
l78730:
    s80 = 1;
    s9c |= 1;
l78744:
    if (r6 != 0) func_02066fa8(r6, id);
    r = Battle_AppendUnitResultNode(e, 0, 0);
    r->b6 = s68;
    *(B44 *)((u8 *)r + 0x1c) = buf2c4;
    r->f10 = r6;
    r->f14 = s60;
    r->b4 = s74;
    r->n = 0;
    r->f178 = sc4[0];
    r->f179 = sc4[1];
    if (r6 != 0) r->dir = (u8)Unit_GetBattleSlotProperty(r6, 0x30);
    if (s68 != 0) {
        if (r6 != 0 && e->f38 != 0 && func_02062228(e->f38, r6) != 0) {
            func_02067030(r6);
            func_020670a8(e->f38);
        }
        r->n = r->n + 1;
        goto l7926c;
    }
    if (r6 != 0 && func_020635a4(r6) == 0) func_02067010(r6);
    r->u.el[0].f6 = Unit_GetNthWeapon(e->f38, G8(0xc937));
    BattleResult_BuildUnitPresentation(g, r->u.el, res, r7, s8c, s88, 0, 0, p13 ? 0 : e->f38, r6, r->u.el[0].f6, id, d->kind, p8, 1);
    Battle_AppendResultNotifications(p0, res, r7, e->f38, r6);
    sc0 = (R *)((u8 *)r + 0x98);
    r->n = r->n + 1;
    if (func_02071be8(res, r7) != 0) {
        BattleResult_BuildUnitPresentation(g, sc0, res, r7, s8c, s88, 0, 1, p13 ? 0 : e->f38, r6, ((u16 *)sc0)[3], id, d->kind, p8, 1);
        sc0 = (R *)((u8 *)sc0 + 0x38);
        r->n = r->n + 1;
    }
    q.q144 = BattleResult_GetOutcomeFlags(res, r7);
    if (p7 == 0) {
        if (func_02076274(res, r7) != 0 || func_020762ac(res, r7) != 0) {
            if (func_020762ac(res, r7) != 0) {
                if (Battle_FindTraversableTileBeyondUnit(e->f38, r6, &q.q13b, &q.q13a) == 0) {
                    q.q13b = Unit_GetBattleSlotProperty(r6, 0x2e);
                    q.q13a = Unit_GetBattleSlotProperty(r6, 0x2f);
                }
            } else {
                u32 tx = Unit_GetBattleSlotProperty(r6, 0x2e);
                u32 ty = Unit_GetBattleSlotProperty(r6, 0x2f);
                Battle_ChooseRandomTraversableDestination(r6, (u8)tx, (u8)ty, &q.q13b, &q.q13a);
            }
            r->b5 = 1;
            r->u.tail.f174 = q.q13b;
            r->u.tail.f175 = q.q13a;
            {
                u8 *rr = (u8 *)Unit_GetProperty(r6, 1);
                rr[8] = q.q13b;
                rr[9] = q.q13a;
            }
            Battle_QueueUnitTileInteractions(g, p8, r6);
        }
    }
    if (p7 == 0 && func_020762e4(res, r7) != 0) {
        u32 tx = Unit_GetBattleSlotProperty(r6, 0x2e);
        u32 ty = Unit_GetBattleSlotProperty(r6, 0x2f);
        Battle_FindNearbyTraversableUnitDestination(e->f38, r6, (u8)tx, (u8)ty, &q.q139, &q.q138);
        r->b5 = 1;
        r->u.tail.f174 = q.q139;
        r->u.tail.f175 = q.q138;
        {
            u8 *rr = (u8 *)Unit_GetProperty(r6, 1);
            rr[8] = q.q139;
            rr[9] = q.q138;
        }
        Battle_QueueUnitTileInteractions(g, p8, r6);
    }
    if (sb0 == 0) {
        sb0 = 1;
        s98 = Battle_ResolveSelfAbilityEffects(res + r7, p0, g, d, e, p4, p5, x7c, y78, p7, 0, p8);
    }
    if (scc->b21 != 0 && Unit_GetNthWeapon(e->f38, 1) != 0) {
        s8 sy;
        s8 sx;
        if (r6 == 0) {
            s8c = 0xff;
            s88 = 0xff;
        } else {
            s8c = func_02062df8(r6, id);
            s88 = func_02062e9c(r6, id);
        }
        G8(0xc937) = 1;
        if (d->kind == 4 && d->b2 != 0) G8(0xc937) = 0;
        ((u16 *)sc0)[3] = Unit_GetNthWeapon(e->f38, G8(0xc937));
        if (r6 == 0) {
            r7 = 0;
            goto l78fc0;
        }
        if (s60 == 0) {
            x7c = (u8)Unit_GetBattleSlotProperty(r6, 0x2e);
            y78 = (u8)Unit_GetBattleSlotProperty(r6, 0x2f);
        }
        if (d->b8 != 0 || s60 != 0) s3c = 1; else s3c = 0;
        if (sac != 0 || func_020621f8(r6) != 0 || Unit_TestFlagSafe(r6, 2) != 0) r7 = 1; else r7 = 0;
        s4c = e->f38;
        MI_CpuFill8(&d1d0, 0, 0x1c);
        d1d0.a = (u32)g;
        d1d0.b = s4c;
        d1d0.c = r6;
        d1d0.h0 = id;
        d1d0.b0 = p4;
        d1d0.b1 = p5;
        d1d0.k = p12;
        d1d0.b2 = sx = x7c;
        d1d0.b3 = sy = y78;
        d1d0.f0 = p7;
        d1d0.f1 = (s60 == 0 && p9 == 0) ? 1 : 0;
        d1d0.h1 = id;
        d1d0.f2 = 0;
        d1d0.f3 = r7;
        d1d0.f4 = s3c;
        d1d0.f6 = d->b8;
        d1d0.f7 = d->b14;
        d1d0.f8 = (u8)p13;
        if (p9 != 0) d1d0.f5 = 1;
        s94 = Battle_CheckReactionAbilityFromUnitFlags(e->f38, r6, p4, p5, sx, sy, id, &q.q140);
        r7 = Battle_CalculateAbilityEffectResults(res, &d1d0);
        sa4 |= func_020763e4(res, r7);
        if (func_02076354(res, r7) != 0) s70 = 1;
        if (func_0207631c(res, r7) != 0) s6c = 1;
        if (func_020763d4(res, r7) != 0) s64 = 1;
        if (func_020763f4(res, r7) != 0) {
            s80 = 1;
            s9c |= 1;
        }
    l78fc0:
        G8(0xc937) = 0;
        BattleResult_BuildUnitPresentation(g, sc0, res, r7, s8c, s88, 0, 0, p13 ? 0 : e->f38, r6, ((u16 *)sc0)[3], id, d->kind, p8, 1);
        Battle_AppendResultNotifications(p0, res, r7, e->f38, r6);
        q.q148 = BattleResult_GetOutcomeFlags(res, r7);
        r->n = r->n + 1;
        if (p13 != 0) e->f35 = 8; else e->f35 = 1;
    }
    if (d->b2 == 0 && s60 == 0 && (p7 == 0 || d->b9) && s80 != 0 && BattleResult_HasNonemptyUnitPresentations(r) != 0) {
        s70 |= Battle_TryDisplaceUnitAndApplyHeightChangeEffects(g, p4, p5, (u16)d->fc, e->f38, r6, r, p8, p7, e->f34, p13, p9, wk308);
    }
    if (s60 == 0) {
        x7c = (u8)Unit_GetBattleSlotProperty(r6, 0x2e);
        y78 = (u8)Unit_GetBattleSlotProperty(r6, 0x2f);
    }
    if (s38 == 0 && func_020621f8(r6) != 0) s38 = 1; else s38 = 0;
    if (s34 == 0 && Unit_TestFlagSafe(r6, 2) != 0) s34 = 1; else s34 = 0;
    if (s38 != 0 || s34 != 0 || s64 != 0) {
        Battle_AppendUnitStateChangeRecord(r6, s34, s64, s70, s6c, 0, sa8, p8);
    }
    if (r6 == 0 || s34 != 0 || s38 != 0) {
        r->f18 = 0xff;
    } else {
        r->f18 = Unit_GetStateAnimationId(r6);
    }
l7926c:
    if (s60 == 0 && p9 == 0 && r6 != 0) {
        r7 = Battle_CheckReactionAbilityFromUnitFlags(e->f38, r6, p4, p5, (s8)x7c, (s8)y78, id, &q.q13e);
        if (func_02048da8(q.q13e) != 0) {
            if (!(s94 != 0 && r7 != 0)) r7 = 0;
        }
        if (p13 != 0) {
            if (func_02072d30(q.q13e) == 0) r7 = 0;
        }
        {
            s32 okv = r7;
            r7 = BattleResult_SumPresentationValueChanges(r, &q.q13c);
            if (okv == 0) goto n79a58;
        }
        s58 = 0;
        switch (q.q13e) {
        case 0x336:
        case 0x337:
        case 0x338:
        case 0x348:
        case 0x34b:
            if (Unit_TestFlag(r6, 3) == 0) goto n79a14;
        case 0x341:
        case 0x343:
        case 0x344:
        case 0x346:
        case 0x34a:
        case 0x34c:
            if (sa4 == 0 && q.q13e == 0x34a) goto n79a14;
            if (r7 <= 0) goto n79a14;
            if (q.q13e == 0x344) r7 = (s16)sa0;
            Battle_QueueUnitFollowupAction(p8, e->f38, r6, q.q13e, (u16)e->a.fc, (u16)e->a.f10, r7);
            goto n79a14;
        case 0x339:
            func_02076080(r, 0x1f);
            r->dir = Dir_FromDelta((s8)(p4 - x7c), (s8)(p5 - y78));
            r->u.el[0].f8 |= 0x100;
            {
                s32 k;
                k = 0;
                goto c79488;
            b79488:
                r->u.el[k].f4 = 0;
                k++;
            c79488:
                if (k < r->n) goto b79488;
            }
            if (flg(e->f38, 1)) {
                if (!flg(r6, 1)) {
                    O8 *bk = (O8 *)Mem_AllocHeap5Tail(0x20);
                    MI_CpuFill8(bk, 0, 0x20);
                    *(u16 *)((u8 *)bk + 0x10) = d->t18.half;
                    *(u8 *)((u8 *)bk + 0x1c) = 0;
                    *(u32 *)(p0 + 0x18) = List_Append(*(u32 *)(p0 + 0x18), bk);
                }
            }
            if (!flg(r6, 1)) Inventory_AdjustQuantity(d->t18.half, 1);
            s58 = 1;
            goto n79a14;
        case 0x347:
            if (r7 <= 0) goto n79a14;
        case 0x33a:
        case 0x33b:
        case 0x345:
            if (q.q13e == 0x345) {
                if (!(r7 > 0 && q.q13c > 0)) goto n79a14;
                r->u.el[0].f4 |= 0x200;
            }
            func_02076080(r, 0x17);
            s58 = 1;
            goto n79a14;
        case 0x33c:
            func_02076080(r, 0x16);
            r->u.el[0].f4 |= 0x200;
        case 0x33d:
        case 0x33f:
        case 0x340:
            if (q.q13e == 0x33f) {
                if (BattleResult_HasNonemptyUnitPresentations(r) == 0) goto n79a14;
            }
        case 0x349:
            Battle_QueueUnitFollowupAction(p8, e->f38, r6, q.q13e, (u16)e->a.fc, (u16)e->a.f10, r7);
            goto n79a14;
        case 0x33e:
            e->f2c |= 2;
            func_02076080(r, 0x20);
            r7 = e->f38;
            s48 = e->a.fc;
            MI_CpuFill8(&d168, 0, 0x1c);
            d168.a = (u32)g;
            d168.b = r7;
            d168.c = r7;
            d168.h0 = s48;
            d168.h1 = s48;
            d168.b0 = p4;
            d168.b1 = p5;
            d168.b2 = (s8)p4;
            d168.b3 = (s8)p5;
            d168.k = p12;
            d168.f0 = p7;
            d168.f1 = 0;
            d168.f2 = 0;
            d168.f3 = 0;
            d168.f4 = 0;
            r7 = Battle_CalculateAbilityEffectResults(res, &d168);
            r->dir = Dir_FromDelta((s8)(p4 - x7c), (s8)(p5 - y78));
            r = Battle_AppendUnitResultNode(e, 0, 1);
            r->dir = e->f34;
            *(B44 *)((u8 *)r + 0x1c) = buf2c4;
            r->f10 = e->f38;
            r->n = r->n + 1;
            r->b4 = s74;
            *(B16 *)((u8 *)r + 0x1c) = *(B16 *)((u8 *)&buf2c4 + 0x20);
            *(B16 *)((u8 *)r + 0x3c) = *(B16 *)&buf2c4;
            s8c = func_02062df8(e->f38, (u16)e->a.fc);
            s88 = func_02062e9c(e->f38, (u16)e->a.fc);
            r->u.el[0].f6 = Unit_GetNthWeapon(e->f38, 0);
            BattleResult_BuildUnitPresentation(g, r->u.el, res, r7, s8c, s88, 0, 0, 0, e->f38, 0, 0, 0, p8, 1);
            s70 = 0;
            if (func_02076354(res, r7) != 0) s70 = 1;
            if (func_0207631c(res, r7) != 0) s6c = 1;
            if (func_020763f4(res, r7) != 0) {
                Dir_GetDelta(e->f34, &q.q137, &q.q136);
                q.q137 *= -1;
                q.q136 *= -1;
                s70 |= Battle_TryDisplaceUnitAndApplyHeightChangeEffects(g, x7c, y78, 0x31f, r6, e->f38, r, p8, p7, Dir_FromDelta(q.q137, q.q136), 0, 1, wk308);
            }
            if (func_020621f8(e->f38) != 0 || Unit_TestFlagSafe(e->f38, 2) != 0) {
                Battle_AppendUnitStateChangeRecord(e->f38, Unit_TestFlagSafe(e->f38, 2), 0, s70, s6c, 0, 0, p8);
            }
            s58 = 1;
            goto n79a14;
        case 0x342:
            Battle_QueueUnitFollowupAction(p8, e->f38, r6, q.q13e, (u16)e->a.fc, (u16)e->a.f10, r7);
            goto n79a14;
        default:
            break;
        }
    n79a14:
        if (s58 != 0 && p7 == 0) {
            if (func_020ec1ac(g + 0x94 + 0xc400, r6) != 0) {
                G32(0xc930) |= 8;
            }
        }
    }
n79a58:
    r6 = sb4;
    sb4 = Battle_FindNextResultUnitSlot(s44, r6, wk308);
c79a70:
    if (sb4 >= 0) goto b780e8;
    if (s84 != 0) goto b780e8;
    sb8 = sb8 + 1;
    sc4 = sc4 + 2;
c79aa0:
    if (sb8 < sbc) goto b77ff8;
    if (func_020470b4(id) != 0) {
        s32 nn;
        Dir_ShufflePositions(sc8, sbc);
        nn = sbc;
        if (sbc > 3) nn = 3;
        sc4 = sc8;
        k3 = 0;
        goto c79b6c;
    b79af4:
        r = Battle_AppendUnitResultNode(e, 0, 0);
        r->n = r->n + 1;
        r->u.tail.f174 = sc4[0];
        r->u.tail.f175 = sc4[1];
        SaveData_SetFlag((u16)Dir_GetConfiguredPositionGroupFlagId(Dir_FindConfiguredPositionGroup(sc4)), 1);
        k3++;
        sc4 = sc4 + 2;
    c79b6c:
        if (k3 < nn) goto b79af4;
    }
    if (sb0 == 0) {
        s98 = Battle_ResolveSelfAbilityEffects(res3b4, p0, g, d, e, p4, p5, p4, p5, p7, 0, p8);
    }
    if (func_02047104(id) != 0) {
        sc4 = sc8;
        sb8 = 0;
        goto c79d34;
    b79c00:
        if (Unit_FindAtTile(sc4[0], sc4[1]) == 0) {
            s32 hv;
            u8 dirv;
            if (Battle_HasUnitPlacementCapacity(-1) == 0) goto l79d44;
            dirv = Battle_GetDirectionToFilteredUnitCentroid(flg(a3, 1) == 0, sc4[0], sc4[1]);
            hv = EventScript_ResolvePlacementTemplateIndex(0x7f);
            if (hv != 0xff) {
                hv = Unit_FindOrCreateFromEventTemplate((u8)hv, 0x80, sc4[0], sc4[1], dirv);
                Battle_SetUnitReadinessToOneHundred(hv);
                MenuGraphics_AppendUnitResourceLoad(hv);
                UnitActor_SetVisibleByUnit(hv, 1);
                UnitActor_SetAlphaByUnit(hv, 0);
                r = Battle_AppendUnitResultNode(e, 0, 0);
                r->f10 = hv;
                r->dir = dirv;
                r->u.el[0].f4 |= 0x8000;
                r->u.el[0].fa = 0x1e;
                r->n = r->n + 1;
            }
        }
        sb8 = sb8 + 1;
        sc4 = sc4 + 2;
    c79d34:
        if (sb8 < sbc) goto b79c00;
    }
l79d44:
    if (p7 == 0) {
        if ((func_02047518(id) != 0 && !flg(e->f38, 1)) || d->f4 != 0) {
            if (d->f4 != 0) {
                tl[0] = d->f4;
                s54 = 1;
            } else {
                s54 = UnitList_CollectUnitsWithUnsetTilePosition(tl, 0xc);
                if (func_020474c0(id) != 0) {
                    Mem_Free(sc8);
                    func_02090140(&q.q135, &q.q134);
                    sc8 = Mem_AllocHeap5(Battle_CollectUnitCenteredDiamondTiles(e->f38, 0) << 1);
                    sbc = Battle_CollectUnitCenteredDiamondTiles(e->f38, sc8);
                }
                s54 = Battle_SelectUnitsForFreeTiles(tl, s54, sc8, sbc);
            }
            sc4 = sc8;
            k3 = 0;
            goto c7a168;
        b79e30:
            sb8 = 0;
            goto c7a154;
        b79e4c:
            if (Unit_FindAtTile(sc4[0], sc4[1]) != 0) goto n7a13c;
            if (Unit_IsTileTraversable(tl[k3], (s8)sc4[0], (s8)sc4[1]) == 0) goto n7a13c;
            s50 = (u8 *)Unit_GetProperty(tl[k3], 1);
            if (scc->b1 == 0 && p9 == 0 && e->f38 == tl[k3]) goto n7a164;
            {
                u32 own;
                unsigned long tgt;
                u8 y8 = ((volatile u8 *)sc4)[1];
                u8 x8 = ((volatile u8 *)sc4)[0];
                tgt = tl[k3];
                own = e->f38;
                MI_CpuFill8(&d14c, 0, 0x1c);
                d14c.b = own;
                d14c.b2 = x8;
                d14c.c = tgt;
                d14c.b3 = y8;
                d14c.a = (u32)g;
                d14c.h0 = id;
                d14c.b0 = p4;
                d14c.b1 = p5;
                d14c.k = p12;
                d14c.f0 = p7;
                d14c.f1 = p8 != 0;
                d14c.f2 = 0;
                d14c.f3 = 0;
                d14c.f4 = 0;
                d14c.h1 = id;
                cnt = Battle_CalculateAbilityEffectResults(res214, &d14c);
                if (cnt == 0) goto n7a13c;
                if (func_020763c4(res214, cnt) == 0) goto n7a13c;
                r = Battle_AppendUnitResultNode(e, 0, 0);
                r->f10 = tl[k3];
                r->u.el[0].f6 = Unit_GetNthWeapon(e->f38, 0);
                s50[8] = sc4[0];
                s50[9] = sc4[1];
                Unit_SetBattleDirectionIfAllowed(tl[k3], Rand_NextU32(0) & 3);
                r->dir = s50[0xa];
                r->f18 = 0xfffe;
                s8c = func_02062df8(tl[k3], (u16)e->a.fc);
                if (d->f4 == 0) s8c = 0x1e;
                tgt = tl[k3];
                s88 = func_02062e9c(tgt, id);
                BattleResult_BuildUnitPresentation(g, r->u.el, res214, cnt, s8c, s88, 0, 0, 0, tgt, 0, 0, 0, p8, 1);
                r->n = r->n + 1;
                UnitActor_SetAlpha(UnitActor_GetOrCreateDefault(g + 0x9db8, tl[k3]), 0);
                goto d7a11c;
            d7a10c:
                (*(void (**)(u32))(*(u32 *)(g + 0xc90c) + 0xc))(1);
            d7a11c:
                if (UnitActor_IsQueueEmptyByUnit(Battle_GetContext() + 0x9db8, tl[k3]) == 0) goto d7a10c;
                goto n7a164;
            }
        n7a13c:
            sb8 = sb8 + 1;
            sc4 = sc4 + 2;
        c7a154:
            if (sb8 < sbc) goto b79e4c;
        n7a164:
            k3++;
        c7a168:
            if (k3 < s54) goto b79e30;
        }
    }
    if (func_02048e08((u16)d->fc) != 0) e->f35 = 0xd;
    e->f32 = Unit_GetStateAnimationId(e->f38);
    if (s98 != 0) {
        O8 *po = (O8 *)p8;
        po->f0c = List_Append(po->f0c, s98);
    }
    if (Battle_CountActionUnitEntries(e) == 0) {
        s9c |= 2;
        *(u16 *)((u8 *)e->f38 + 0x38) = s90;
    }
    Battle_RestoreTemporaryUnitPositions(wk308);
    Battle_MoveDisplacementMarksToFinalUnitResults(e);
    Mem_Free(sc8);
    Battle_ProcessQueuedUnitTileInteractions(p0, g, p8, p7);
    return s9c;
}
