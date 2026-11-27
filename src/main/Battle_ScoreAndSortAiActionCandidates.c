#include "types.h"
typedef struct Ent {
    struct Ent *next; u8 pad4[0xc]; u32 f10; s32 f14; u32 f18; u32 f1c; u32 f20;
    u16 f24; s16 f26; s16 f28; s16 f2a; s16 f2c; s16 f2e; u8 pad30[0x18];
} Ent;
typedef struct { Ent *head; } L;
typedef struct { u8 p[4]; u8 f4; u8 f5; } G;
extern G *gBattleCurrentUnitAiRuntime;
extern u32 Unit_TestFlag(u32 o, u32 n);
extern L *Battle_GetCurrentAiActionList(u32 *a);
extern s32 Ability_IsKindTen(u32 id);
extern s32 Rand_NextU16(void);
extern void Battle_ApplyRandomizedAiActionScorePolarity(void *a, Ent *e);
extern s32 Battle_CalculateAiActionSignedScoreComponent(u32 *a, Ent *e);
extern void Rand_GenerateScaledSignedOffsetPair(Ent *e, s32 *x, s32 *y);
extern u32 Unit_GetProperty(u32 o, u32 n);
extern u32 Unit_GetBattleSlotProperty(u32 o, u32 n);
extern s32 abs(s32 v);
extern s32 Battle_RollScaledAiActionScore(u32 *a, s32 n);
extern Ent *List_Remove(Ent *h, Ent *e);
extern Ent *List_Prepend(Ent *h, Ent *e);
extern void Array_SortRecordsWithWorkspace(void *buf, void *base, u32 sz, u32 n, void *cmp);
extern void Battle_CompareAiActionScoresDescending(void);
#pragma opt_loop_invariants off
static inline BOOL fl4(Ent *e) { return (Unit_GetProperty(e->f10, 8) & 4) != 0; }

void Battle_ScoreAndSortAiActionCandidates(u32 *a, u32 mode)
{
    Ent *list[384];
    u32 fa;
    Ent *e;
    u32 B3;
    u32 buf[25];
    u32 B4;
    s32 r7;
    s32 y5;
    s32 x4c;
    s32 c;
    s32 x48;
    s32 y6;
    s32 r8;
    s32 x44;
    s32 cnt;
    u32 A4;
    s32 xx;
    L *l;
    G *g;
    s32 x40;
    u32 k;
    u32 A3;

    fa = Unit_TestFlag(a[0], 0x10);
    cnt = 0;
    k = (u8)mode;
    l = Battle_GetCurrentAiActionList(a);
    e = l->head;
    goto cond;
body:
    {
        if (Ability_IsKindTen(e->f24) != 0) {
            e->f14 = 1;
            goto push;
        }
        switch (k) {
        case 0:
            e->f14 = Rand_NextU16() % 256 + 1;
            Battle_ApplyRandomizedAiActionScorePolarity(a, e);
            break;
        case 1:
        case 2:
            switch (e->f18 & 7) {
            case 1:
            case 2:
                Rand_GenerateScaledSignedOffsetPair(e, &x4c, &x48);
                e->f14 = x4c + x48;
                break;
            case 0:
                e->f14 = Battle_CalculateAiActionSignedScoreComponent(a, e);
                break;
            }
            if (k == 2) {
                if (e->f14 < 0) e->f14 = e->f14 << 8;
                e->f14 *= -1;
                if (e->f20 & 1) e->f14 *= -1;
            } else {
                if (e->f14 > 0) e->f14 = e->f14 << 8;
                if (!(e->f20 & 1)) e->f14 *= -1;
            }
            if (mode & 0x100) {
                if (fl4(e)) e->f14 = e->f14 << 8;
            }
            if (e->f14 == 0) e->f14 = -4000;
            break;
        case 3:
        case 4:
            Rand_GenerateScaledSignedOffsetPair(e, &x44, &x40);
            r8 = 0;
            r7 = 0;
            if (k == 3) {
                A3 = Unit_GetProperty(e->f10, 0x1e);
                B3 = Unit_GetProperty(e->f10, 0x20);
                if (x44 != 0) r7 = 100 * x44 / (s32)A3;
                if (x40 != 0) r8 = 100 * x40 / (s32)B3;
            } else {
                A4 = Unit_GetProperty(e->f10, 0x1d);
                B4 = Unit_GetProperty(e->f10, 0x1f);
                if (A4 != 0 && x44 != 0) r7 = 100 * x44 / (s32)A4;
                if (B4 != 0 && x40 != 0) r8 = 100 * x40 / (s32)B4;
            }
            if (r7 == 0 && x44 != 0) {
                if (x44 > 0) r7 = 1; else r7 = -1;
            }
            if (r8 == 0 && x40 != 0) {
                if (x40 > 0) r8 = 1; else r8 = -1;
            }
            c = 0;
            if (e->f18 & 0x40) c = Battle_RollScaledAiActionScore(a, e->f26);
            else if (e->f18 & 0x80) c = -Battle_RollScaledAiActionScore(a, e->f26);
            if (!(e->f20 & 1)) {
                r7 *= -1;
                r8 *= -1;
                c *= -1;
            }
            e->f14 = c + (r7 + r8);
            if (mode & 0x100) {
                if (fl4(e)) e->f14 = e->f14 << 8;
            }
            break;
        case 5:
            g = gBattleCurrentUnitAiRuntime;
            xx = (u8)Unit_GetBattleSlotProperty(e->f10, 0x2e);
            y5 = (u8)Unit_GetBattleSlotProperty(e->f10, 0x2f);
            e->f14 = (s16)(abs(xx - g->f4) + abs(y5 - g->f5));
            Battle_ApplyRandomizedAiActionScorePolarity(g, e);
            if (mode & 0x100) {
                if (fl4(e)) e->f14 = 0x400;
            }
            break;
        case 6:
            g = gBattleCurrentUnitAiRuntime;
            xx = (u8)Unit_GetBattleSlotProperty(e->f10, 0x2e);
            y6 = (u8)Unit_GetBattleSlotProperty(e->f10, 0x2f);
            e->f14 = (s16)(0x400 - (abs(xx - g->f4) + abs(y6 - g->f5)));
            Battle_ApplyRandomizedAiActionScorePolarity(g, e);
            if (mode & 0x100) {
                if (fl4(e)) e->f14 = 0x400;
            }
            break;
        case 7:
            e->f14 = 9999 - Unit_GetProperty(e->f10, 0x1d);
            if (e->f14 > 0 && (mode & 0x100)) {
                if (fl4(e)) e->f14 = 0x2710;
            }
            Battle_ApplyRandomizedAiActionScorePolarity(a, e);
            break;
        case 8:
            e->f14 = Unit_GetProperty(e->f10, 0x1d);
            if (e->f14 > 0 && (mode & 0x100)) {
                if (fl4(e)) e->f14 = 0x2710;
            }
            Battle_ApplyRandomizedAiActionScorePolarity(a, e);
            break;
        case 10:
            if (e->f2c >= 0) {
                e->f14 = -1;
            } else {
                e->f14 = abs(e->f2c);
                if (mode & 0x100) {
                    if (fl4(e)) e->f14 = 0x2710;
                }
            }
            break;
        default:
            break;
        }
        if (mode & 0x800) {
            if (e->f14 > 0 && e->f28 == 0) e->f14 = -1;
        }
        if (mode & 0x1000) {
            if (e->f14 > 0 && e->f2a == 0) e->f14 = -1;
        }
        if ((mode & 0x200) || (e->f18 & 0x800)) {
            if (e->f14 > 0) e->f14 = 0x2710;
        }
        if (mode & 0x400) {
            if (e->f14 > 0) e->f14 = Rand_NextU16() % e->f14 + 1;
        }
        if (e->f20 & 0x20) {
            if (e->f14 > 0) {
                e->f14 = e->f14 >> 1;
                if (e->f14 == 0) e->f14 = 1;
            }
        }
        if (e->f20 & 0x80) {
            if (e->f14 > 0) e->f14 = e->f14 * 2 + 0x1388;
        }
        if (fa != 0) {
            if (e->f24 == 0x31f) {
                if (e->f14 > 0) e->f14 = 0x3a98;
            }
        }
    push:
        list[cnt] = e;
        cnt++;
        l->head = List_Remove(l->head, e);
        e = l->head;
    }
cond:
    if (e != 0) goto body;
    Array_SortRecordsWithWorkspace(buf, list, 4, cnt, Battle_CompareAiActionScoresDescending);
    if (cnt == 0) return;
    {
        s32 j;
        j = cnt - 1;
        goto jc;
    jb:
        l->head = List_Prepend(l->head, list[j]);
        j--;
    jc:
        if (j >= 0) goto jb;
    }
}
