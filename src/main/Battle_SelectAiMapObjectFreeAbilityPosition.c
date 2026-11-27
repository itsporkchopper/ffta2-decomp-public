#include "types.h"
#pragma opt_lifetimes off
#pragma opt_loop_invariants off
#pragma opt_propagation off
#pragma opt_strength_reduction off
typedef struct N { struct N *next; u8 p0[0xc]; u16 h10; } N;
typedef struct { u16 a; u16 b; } P;
typedef struct { u8 a, b; } Pr;
extern void BattleMapObject_CountActiveEntriesByGroup(u8 *a, u8 *b, u8 *c);
extern s32 Unit_GetProperty(u32 a, s32 b);
extern N **Battle_GetCurrentAiAbilityList(u8 *s);
extern s32 Ability_UsesMapObjectPlacementTargeting(u32 a);
extern s32 Rand_NextU16(void);
extern void Array_SortRecordsWithWorkspace(void *a, void *b, s32 c, s32 d, void *e);
extern s32 Battle_CompareAiAbilityShuffleKeys(void *a, void *b);
extern u8 *Battle_GetContext(void);
extern u8 *UnitActor_FindByUnit(u8 *p, u32 id);
extern u32 Unit_GetBattleSlotProperty(u32 id, u32 k);
extern s32 Array_SortGridIndicesByMode(u8 *s, s32 k, u32 n);
extern void Array_GetSortedGridCoordinates(u8 *s, s32 i, u8 *r, u8 *q);
extern s32 Battle_IsTileAllowedForMapObjectPlacement(u32 a, u32 b);
extern u32 Unit_FindAtTile(u32 a, u32 b);
extern s32 BattleMapObject_FindFirstEntryAtTile(u8 *p, u32 a, u32 b);
extern u32 Unit_GetNthWeapon(u32 a, s32 b);
extern s32 Battle_BuildAbilityTileList(u8 *p, u32 a, u32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h);
extern void Battle_PushAiTileListLevel(u8 *s);
extern void Battle_PopAiTileListLevel(u8 *s);
extern s32 Battle_IsActorTileAllowedBySearchAndObjects(u8 *h, u32 a, u32 b, u32 c);
static inline BOOL chk(u32 p) { return (Unit_GetProperty(p, 8) & 1) != 0; }
s32 Battle_SelectAiMapObjectFreeAbilityPosition(u8 *self, u16 *a, s32 b, s32 c, u8 *s0, u8 *s1, s32 s2)
{
    P arr[0x20];
    u8 tmp[0x65];
    Pr fb;
    u8 x;
    u8 y;
    u8 px;
    u8 py;
    u8 v3e;
    u8 v3d;
    u8 v3c;
    s32 total;
    s32 m;
    s32 cnt;
    s32 k;
    u32 lm;
    u16 id;
    u32 q;
    s32 j;
    u8 *tab;
    u8 *w;
    u8 *h;
    s32 cnt2;
    N *n;
    u8 *p;
    fb.b = 0xff;
    fb.a = 0xff;
    BattleMapObject_CountActiveEntriesByGroup(&v3e, &v3d, &v3c);
    if (chk(*(u32 *)self)) {
        if (v3d >= 8) return 0;
    } else if (!chk(*(u32 *)self)) {
        if (v3e >= 8) return 0;
    }
    if (s1 == 0 || (*(u32 *)(self + 0x11008) & 2) == 0) {
        if (s0 == 0 || (*(u32 *)(self + 0x11008) & 1) == 0) return 0;
    }
    cnt = 0;
    n = *Battle_GetCurrentAiAbilityList(self);
    goto cn;
bn:
    if (Ability_UsesMapObjectPlacementTargeting(n->h10) != 0) {
        arr[cnt].a = n->h10;
        arr[cnt].b = Rand_NextU16();
        cnt++;
    }
    n = n->next;
cn:
    if (n != 0) goto bn;
    if (cnt == 0) return 0;
    Array_SortRecordsWithWorkspace(tmp, arr, 4, cnt, Battle_CompareAiAbilityShuffleKeys);
    h = UnitActor_FindByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, *(u32 *)self);
    lm = Unit_GetBattleSlotProperty(*(u32 *)self, 0x34);
    total = Array_SortGridIndicesByMode(self, b, 1);
    tab = self + 8 + 0x10000;
    m = 0;
    goto cm;
bm:
    Array_GetSortedGridCoordinates(self, m, &x, &y);
    if (Battle_IsTileAllowedForMapObjectPlacement(x, y) == 0) goto nm;
    q = Unit_FindAtTile(x, y);
    if (s0 != 0) {
        s0[0] = x;
        s0[1] = y;
    }
    if (BattleMapObject_FindFirstEntryAtTile(Battle_GetContext() + 0x328 + 0xc400, x, y) != 0) goto nm;
    if (*(u32 *)self == q) {
        if ((*(u32 *)(self + 0x11008) & 2) == 0) goto nm;
    } else if (q != 0) goto nm;
    k = 0;
    goto ck;
bk:
    id = arr[k].a;
    cnt2 = Battle_BuildAbilityTileList(tab, *(u32 *)self, Unit_GetNthWeapon(*(u32 *)self, 0), id, 0x10, x, y, (s8)x, (s8)y);
    if (cnt2 == 0) goto nk;
    Battle_PushAiTileListLevel(self);
    w = self + 0x80 + *(s32 *)(self + 0x74) * 0x802;
    j = 0;
    *(u16 *)(w + 0x800) = j;
    goto cj;
bj:
    p = tab + j * 2;
    if (s1 == 0 || (*(u32 *)(self + 0x11008) & 2) == 0) {
        if (p[0] != self[4] || p[1] != self[5]) goto nj;
    }
    ((u16 *)w)[(*(u16 *)(w + 0x800))++] = self[8] * p[1] + p[0];
nj:
    j++;
cj:
    if (j < cnt2) goto bj;
    if (*(u16 *)(w + 0x800) == 0) {
        Battle_PopAiTileListLevel(self);
        goto nk;
    }
    Array_SortGridIndicesByMode(self, c, 0);
    j = 0;
    w += 0x800;
    goto cj2;
bj2:
    Array_GetSortedGridCoordinates(self, j, &px, &py);
    if (Battle_IsActorTileAllowedBySearchAndObjects(h, px, py, (u16)lm) != 0) {
        if (s1 != 0 && (*(u32 *)(self + 0x11008) & 2)) {
            s1[0] = px;
            s1[1] = py;
            if (s0 == 0 || (*(u32 *)(self + 0x11008) & 1) == 0) {
                if (px == self[4] && py == self[5]) {
                    Battle_PopAiTileListLevel(self);
                    return 0;
                }
                Battle_PopAiTileListLevel(self);
                return 3;
            }
            if (px == self[4] && py == self[5]) {
                *a = id;
                Battle_PopAiTileListLevel(self);
                return 2;
            }
            *a = id;
            Battle_PopAiTileListLevel(self);
            return 1;
        }
        if (px == self[4] && py == self[5]) {
            *a = id;
            Battle_PopAiTileListLevel(self);
            return 2;
        }
    } else {
        if (fb.a == 0xff && Battle_IsActorTileAllowedBySearchAndObjects(h, px, py, 0xff) != 0) {
            fb.a = px;
            fb.b = py;
        }
    }
nj2:
    j++;
cj2:
    if (j < *(u16 *)w) goto bj2;
    Battle_PopAiTileListLevel(self);
nk:
    k++;
ck:
    if (k < cnt) goto bk;
nm:
    m++;
cm:
    if (m < total || m < s2) goto bm;
    if (fb.a != 0xff && s1 != 0 && (*(u32 *)(self + 0x11008) & 2)) {
        *(Pr *)s1 = fb;
        return 3;
    }
    return 0;
}
