#include "types.h"
#pragma opt_propagation off
typedef struct { u8 p0[4]; u8 b4, b5; u8 p1[2]; u8 b8, b9; } S;
extern s32 Battle_HasUnitPlacementCapacity(s32 a);
extern s32 EventScript_ResolvePlacementTemplateIndex(s32 a);
extern s32 Battle_BuildAbilityTileList(u8 *p, u32 a, u32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h);
extern u32 Unit_FindAtTile(u32 a, u32 b);
extern s32 Rand_NextU16(void);
extern void Array_SortGridIndicesByMode(u8 *s, s32 k, u32 n);
extern void Array_GetSortedGridCoordinates(u8 *s, s32 i, u8 *r, u8 *q);
s32 Battle_FindUnoccupiedAiAbilityTile(u8 *self, s32 a, s32 b, u8 *c)
{
    u32 x, y;
    u16 *cnt;
    u8 *p;
    s32 n;
    s32 i;
    u8 *base;
    if (Battle_HasUnitPlacementCapacity(-1) == 0) return 0;
    if (EventScript_ResolvePlacementTemplateIndex(0x7f) == 0xff) return 0;
    y = self[5];
    x = self[4];
    p = self + 8 + 0x10000;
    n = Battle_BuildAbilityTileList(p, *(u32 *)self, 0, a, 0, x, y, (s8)x, (s8)y);
    if (n == 0) return 0;
    base = self + 0x80 + *(s32 *)(self + 0x74) * 0x802;
    cnt = (u16 *)(base + 0x800);
    *cnt = 0;
    i = 0;
    goto cd;
bd:
    if (Unit_FindAtTile(p[0], p[1]) == 0) {
        u16 *t = (u16 *)base;
        t[t[0x400]++] = self[8] * p[1] + p[0];
    }
    i++;
    p += 2;
cd:
    if (i < n) goto bd;
    {
        u32 v = *(u16 *)(base + 0x800);
        s32 q;
        s32 r;
        if (v == 0) return 0;
        q = v >> 2;
        r = Rand_NextU16() % q;
        Array_SortGridIndicesByMode(self, b, 0);
        Array_GetSortedGridCoordinates(self, r, c, c + 1);
    }
    return 2;
}
