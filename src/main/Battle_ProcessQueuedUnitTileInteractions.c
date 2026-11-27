#include "types.h"
#pragma opt_lifetimes off
#pragma opt_common_subs off

typedef struct Node { u8 pad[0x10]; u32 id; } Node;
typedef struct { u8 pad[0x14]; Node *f14; } Cx;
typedef struct { u8 pad[0x12]; u8 b12; } Pt;
typedef struct { u8 pad[0x35]; u8 b35; } Ob;
typedef struct {
    u8 pad[0x10];
    u32 f10;
    u8 pad14[4];
    u16 h18;
    u8 n : 4;
    u8 hi1a : 4;
    u8 f1b : 4;
    u8 hi1b : 4;
} Un;
typedef struct {
    s32 s6c;
    u32 pad70;
    s32 s74;
    u32 pad78;
    u8 b7c[12];
    u8 b88[12];
    u32 pad94;
} L;

extern s32 Unit_GetFootprintTiles(void *buf, u32 id, u32 a, u32 b);
extern Pt *BattleMapObject_FindFirstEntryAtTile(void *p, u8 x, u8 y);
extern Pt *BattleMapObject_FindNextEntryAtTile(Pt *p, u8 x, u8 y);
extern u32 *BattleMapObject_GetTileData(Pt *p);
extern Ob *Battle_AppendActionResultNode(u32 a);
extern Un *Battle_AppendUnitResultNode(Ob *q, u32 a, u32 b);
extern s32 func_020621f8(u32 id);
extern s32 Unit_TestFlagSafe(u32 id, u32 k);
extern u32 Unit_GetBattleSlotProperty(u32 id, u32 k);
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern void MI_CpuCopy8(void *d, void *s, u32 n);
extern u32 Unit_IsFlagFiveSet(u32 id);
extern u32 Unit_CanTriggerEquipmentRecovery(u32 id);
extern s32 BattleCalc_CallFunction(void *q, s32 n, s32 x, const void *tab, ...);
extern u32 Unit_GetAbilityResultAnimationId(u32 id, u32 k);
extern u32 Unit_GetAbilityEmptyResultAnimationId(u32 id, u32 k);
extern void BattleResult_BuildUnitPresentation(u8 *g, void *out, void *arr, s32 count, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 id, u32 a11, u32 a12, u32 a13, void *a14, u32 a15);
extern void Battle_AppendUnitStateChangeRecord(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g, void *h);
extern Node *List_Remove(void *list, void *n);
extern const u8 gBattleTileInteractionValueQueryArgumentFormat[];
extern const u8 gBattleTileInteractionApplyOperationArgumentFormat[];

void Battle_ProcessQueuedUnitTileInteractions(u32 A, u8 *B, Cx *C)
{
    Node *n;
    Pt *p;
    u32 r7;
    Un *r8;
    s32 r9;
    L l;
    u8 buf[0x14];
    u32 v4c;
    s32 v48;
    u8 x;
    u8 y;
    s32 cnt;
    s32 i;
    s32 t1;
    u32 v34;

    n = C->f14;
    if (n == 0) return;
    goto cond0;
body0:
    cnt = Unit_GetFootprintTiles(buf, n->id, 0xff, 0xff);
    i = 0;
    goto cond1;
body1:
    x = ((u8 (*)[2])buf)[i][0];
    y = ((u8 (*)[2])(buf + 1))[i][0];
    p = BattleMapObject_FindFirstEntryAtTile(B + 0x328 + 0xc400, x, y);
    goto cond2;
body2:
    if (p->b12 == 0) {
        p->b12 = 1;
        r7 = (u32)Battle_AppendActionResultNode(A);
        ((Ob *)r7)->b35 = 0xc;
        r9 = func_020621f8(n->id);
        v48 = Unit_TestFlagSafe(n->id, 2);
        MI_CpuFill8(&l, 0, 0x2c);
        MI_CpuFill8(B + 0x4c0 + 0xc000, 0, 0xc);
        MI_CpuFill8(B + 0xb4 + 0xc400, 0, 0xc);
        r8 = Battle_AppendUnitResultNode((Ob *)r7, 0, 0);
        r8->f10 = n->id;
        r8->f1b = (u8)Unit_GetBattleSlotProperty(n->id, 0x30);
        r8->h18 = (u8)((*BattleMapObject_GetTileData(p) << 20) >> 28);
        r7 = Unit_IsFlagFiveSet(n->id);
        v34 = Unit_CanTriggerEquipmentRecovery(n->id);
        if (r7 != 0) v34 = 0;
        l.s74 = BattleCalc_CallFunction(B + 0x6c + 0xc400, 4, 0x4001, gBattleTileInteractionValueQueryArgumentFormat, n->id, BattleMapObject_GetTileData(p), 0);
        l.s6c = BattleCalc_CallFunction(B + 0x6c + 0xc400, 0, 0x4001, gBattleTileInteractionApplyOperationArgumentFormat, n->id, BattleMapObject_GetTileData(p), l.s74, 0);
        MI_CpuCopy8(B + 0x4c0 + 0xc000, l.b88, 0xc);
        MI_CpuCopy8(B + 0xb4 + 0xc400, l.b7c, 0xc);
        v4c = Unit_GetAbilityResultAnimationId(n->id, 0x31f);
        BattleResult_BuildUnitPresentation(B, (u8 *)r8 + 0x60, &l, 1, v4c, Unit_GetAbilityEmptyResultAnimationId(n->id, 0x31f), 0, 0, 0, n->id, 0, 0, 0, C, 0);
        r8->n++;
        if (r9 == 0 && func_020621f8(n->id) != 0) {
            r9 = 1;
        } else {
            r9 = 0;
        }
        if (v48 == 0 && Unit_TestFlagSafe(n->id, 2) != 0) {
            t1 = 1;
        } else {
            t1 = 0;
        }
        if (r9 != 0 || t1 != 0) {
            Battle_AppendUnitStateChangeRecord(n->id, t1, 0, r7, v34, 0, 0, C);
        }
    }
    p = BattleMapObject_FindNextEntryAtTile(p, x, y);
cond2:
    if (p != 0) goto body2;
    i++;
cond1:
    if (i < cnt) goto body1;
    n = C->f14 = List_Remove(C->f14, n);
cond0:
    if (n != 0) goto body0;
}
