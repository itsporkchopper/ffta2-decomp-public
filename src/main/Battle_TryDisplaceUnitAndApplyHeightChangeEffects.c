#include "types.h"
extern u32 Unit_IsFlagFiveSet(u32 id);
extern u32 Unit_GetBattleSlotProperty(u32 id, u32 k);
extern void Dir_GetDelta(s32 a, s8 *x, s8 *y);
extern s32 Dir_FromDelta(s32 a, s32 b);
extern void Battle_RestoreTemporaryUnitPositions(void *p);
extern s32 Unit_CanBeDisplacedToTile(u32 id, s32 a, s32 b, s32 c, s32 d);
extern s32 BattleScript_CallUnitDisplacementHook(void *p, u32 e, u32 id);
extern u8 *Unit_GetProperty(u32 id, u32 k);
extern s32 BattleSlot_GetProperty(void *p, u32 k);
extern s32 Map_AreWorldPositionsSurfaceConnected(s16 a, s16 b, s16 c, s16 d, u32 e);
extern s32 Map_GetMovementSurfaceHeight(s16 a, s16 b, u32 c);
extern s32 abs(s32 a);
extern u32 Map_GetMaskedTileFlags(u32 a, u32 b);
extern s16 BattleCalc_CallFunction(void *p, u32 a, u32 b, const void *c, u32 d, u32 e, u32 f);
extern u32 Unit_TestFlagSafe(u32 id, u32 k);
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern void MI_CpuCopy8(void *d, void *s, u32 n);
extern void Unit_SetFlag(u32 id, u32 a, u32 b);
extern u32 Unit_CanTriggerEquipmentRecovery(u32 id);
extern void Unit_RecordEquipmentRecoveryUse(u32 id);
extern void Battle_QueueUnitTileInteractions(void *g, u32 a, u32 id);
extern s32 BattleScript_CallEntryFunctionWithArguments(void *p, u32 e, u32 id, u32 d, u32 a, u32 b, u32 c, s32 f);
extern void Battle_ApplySwappedSavedUnitPositions(void *p);
extern const u8 gBattleHeightChangeValueQueryArgumentFormat[];
extern const u8 gBattleHeightChangeApplyValueArgumentFormat[];

typedef struct { u8 t; u8 op; s16 v; } Sub;
typedef struct {
    u8 pad0[4];
    u16 fl;
    u16 pad6;
    u16 cnt : 8;
    u16 hi : 8;
    u16 padA;
    Sub s[11];
} E;
typedef struct {
    u8 pad[0x1a];
    u8 n : 4;
    u8 hi : 4;
    u8 pad1b[0x60 - 0x1b];
    E e[4];
    u8 pad140[4];
    u16 h144;
    u16 pad146;
    u16 lo148 : 8;
    u16 hi148 : 8;
    u16 pad14a;
    u8 b14c;
    u8 b14d;
    s16 h14e;
    u8 pad150[0x15c - 0x150];
    u8 c15c[0xc];
    u8 c168[0xc];
    u8 b174;
    u8 b175;
} Ent;

static inline BOOL nz(s32 f)
{
    switch (f) { default: return 1; case 0: return 0; }
}

s32 Battle_TryDisplaceUnitAndApplyHeightChangeEffects(u8 *g, s32 x, s32 y, u16 d, u32 e, u32 id, Ent *ent, u32 a8, u32 a9, u8 a10, s32 a11, s32 a12, void *a13)
{
    s32 result;
    u32 v1c;
    u32 px;
    u32 py;
    u32 uy;
    s8 dx;
    s8 dy;
    s32 nx;
    s32 ny;
    s32 k;
    u8 *t6;
    u32 f24;
    s16 ax;
    s16 bx;
    s16 by;
    s16 cy;
    u32 ux;
    s32 r4;
    u32 flag;
    s32 rr;
    s32 w;

    result = 0;
    v1c = Unit_IsFlagFiveSet(id);
    px = (u8)Unit_GetBattleSlotProperty(id, 0x2e);
    py = (u8)Unit_GetBattleSlotProperty(id, 0x2f);
    if (a11 != 0) {
        Dir_GetDelta(a10, &dx, &dy);
    } else {
        dx = px - x;
        dy = py - y;
        Dir_GetDelta(Dir_FromDelta(dx, dy), &dx, &dy);
    }
    nx = (s8)(u8)(px + dx);
    ny = (s8)(u8)(py + dy);
    Battle_RestoreTemporaryUnitPositions(a13);
    if (Unit_CanBeDisplacedToTile(id, (s8)px, (s8)py, nx, ny) != 0) {
        ux = (u8)nx;
        k = ent->n - 1;
        if (k < 0) k = 0;
        uy = (u8)ny;
        ent->b174 = ux;
        ent->b175 = uy;
        ent->e[k].fl |= 0x400;
        if (BattleScript_CallUnitDisplacementHook(g + 0x94 + 0xc400, e, id) != 0) {
            *(u32 *)(g + 0xc930) |= 8;
        }
        t6 = Unit_GetProperty(id, 1);
        f24 = Unit_GetBattleSlotProperty(id, 0x45);
        ax = (s16)((BattleSlot_GetProperty(t6, 0x2e) << 5) + 0x10);
        w = BattleSlot_GetProperty(t6, 0x2f);
        bx = (s16)((nx << 5) + 0x10);
        by = (s16)((ny << 5) + 0x10);
        cy = (s16)((w << 5) + 0x10);
        if (Map_AreWorldPositionsSurfaceConnected(ax, cy, bx, by, f24) == 0) {
            r4 = Map_GetMovementSurfaceHeight(bx, by, f24);
            r4 = abs(r4 - Map_GetMovementSurfaceHeight(ax, cy, f24));
            flag = (Map_GetMaskedTileFlags(ux, uy) & 2) ? 1 : 0;
            ent->h14e = BattleCalc_CallFunction(g + 0x6c + 0xc400, 4, 0x4000, gBattleHeightChangeValueQueryArgumentFormat, id, r4 / 16, flag);
            if (ent->h14e != 0) {
                rr = Unit_TestFlagSafe(id, 1);
                ent->h144 |= 1;
                ent->lo148 = 1;
                ent->b14d = 1;
                ent->b14c = 1;
                MI_CpuFill8(g + 0x4c0 + 0xc000, 0, 0xc);
                MI_CpuFill8(g + 0xb4 + 0xc400, 0, 0xc);
                BattleCalc_CallFunction(g + 0x6c + 0xc400, 0, 0x4002, gBattleHeightChangeApplyValueArgumentFormat, id, ent->h14e, a9);
                MI_CpuCopy8(g + 0xb4 + 0xc400, ent->c15c, 0xc);
                MI_CpuCopy8(g + 0x4c0 + 0xc000, ent->c168, 0xc);
                flag = 0;
                if (rr == 0) {
                    w = Unit_TestFlagSafe(id, 1);
                    if (w != 0) flag = 1;
                }
                if (nz(flag)) {
                    if (v1c != 0) {
                        Unit_SetFlag(id, 5, 0);
                    } else if (Unit_CanTriggerEquipmentRecovery(id) != 0) {
                        Unit_RecordEquipmentRecoveryUse(id);
                        v1c = 1;
                    }
                    result = v1c;
                }
            }
        }
        t6[8] = ux;
        t6[9] = uy;
        Battle_QueueUnitTileInteractions(g, a8, id);
        rr = 0;
        if (a12 == 0) {
            rr = BattleScript_CallEntryFunctionWithArguments(g + 0x94 + 0xc400, e, id, d, 0, 0x1000, 0, -1);
        }
        if (rr != 0) {
            *(u32 *)(g + 0xc930) |= 8;
        }
    }
    Battle_ApplySwappedSavedUnitPositions(a13);
    return result;
}
