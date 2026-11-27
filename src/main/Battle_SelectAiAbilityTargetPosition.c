#include "types.h"
typedef struct { u8 pad[0x20]; u32 f20; } R;
extern u32 *Battle_GetCurrentAiActionList(u32 a);
extern R *Battle_FindAiAbilityUnitRecordInList(u32 *l, s32 a, s32 b);
extern s32 Battle_BuildAiAbilityTargetPositionCandidates(u8 *o, s32 a, s32 b, s32 c);
extern void Battle_SortAiPositionCandidates(u8 *o, s32 a, s32 b);
extern u8 *Battle_GetAiPositionCandidate(u8 *o, s32 i);
extern s32 Ability_SkipsTargetTileOccupantRequirement(s32 a);
extern s32 Unit_FootprintContainsTile(u32 a, u32 b, u32 c, u32 d, u32 e);
extern u32 Unit_FindAtTile(u32 a, u32 b);
extern u32 Unit_GetBattleSlotProperty(u32 id, u32 k);
extern s32 Battle_FindUnitReachableDestinationTowardTile(u8 *o, u32 a, u32 b, u8 *c, u8 *d);
s32 Battle_SelectAiAbilityTargetPosition(u8 *self, s32 a, s32 b, s32 c, s32 d, u8 *e, u8 *f, u8 *g, u8 *h)
{
    s32 n;
    u32 q;
    s32 i;
    u8 *p;
    R *r;
    u8 t0, t1;
    if (h == 0 || (h != 0 && *h != 0xff)) {
        r = Battle_FindAiAbilityUnitRecordInList(Battle_GetCurrentAiActionList((u32)self), a, b);
        if (r == 0) return -1;
        if (r->f20 & 0x40) return -1;
    }
    n = Battle_BuildAiAbilityTargetPositionCandidates(self, a, b, (s16)(f != 0 ? 0xff : 0));
    if (n <= 0) return -1;
    Battle_SortAiPositionCandidates(self, c, d);
    i = 0;
    goto cd;
bd:
    p = Battle_GetAiPositionCandidate(self, i);
    if (Ability_SkipsTargetTileOccupantRequirement(a) != 0) goto L1;
    if (Unit_FootprintContainsTile(*(u32 *)self, p[0], p[1], p[2], p[3]) != 0) goto L1;
    q = Unit_FindAtTile(p[2], p[3]);
    if (q == 0 || q == *(u32 *)self) goto nx;
    if (Unit_FootprintContainsTile(q, Unit_GetBattleSlotProperty(q, 0x2e) & 0xff, Unit_GetBattleSlotProperty(q, 0x2f) & 0xff, p[2], p[3]) == 0) goto nx;
L1:
    if (g[0] == p[0] && g[1] == p[1]) {
        if (e == 0) goto nx;
        if ((*(u32 *)(self + 0x11008) & 1) == 0) goto nx;
        e[0] = p[2];
        e[1] = p[3];
        return 2;
    }
    if (Battle_FindUnitReachableDestinationTowardTile(self, p[0], p[1], &t0, &t1) == 0) goto nx;
    if (p[0] != t0 || p[1] != t1) {
        if (h[0] == 0xff) {
            h[0] = t0;
            h[1] = t1;
        }
        if (e == 0 || (*(u32 *)(self + 0x11008) & 1) == 0) return -2;
        goto nx;
    }
    if (f != 0 && e != 0 && (*(u32 *)(self + 0x11008) & 1) && (*(u32 *)(self + 0x11008) & 2)) {
        f[0] = p[0];
        f[1] = p[1];
        e[0] = p[2];
        e[1] = p[3];
        return 1;
    }
    if (f != 0 && (*(u32 *)(self + 0x11008) & 2)) {
        if (h[0] == 0xff) {
            h[0] = t0;
            h[1] = t1;
        }
    }
    if (e == 0 || (*(u32 *)(self + 0x11008) & 1) == 0) return -2;
nx:
    i++;
cd:
    if (i < n) goto bd;
    return -1;
}
