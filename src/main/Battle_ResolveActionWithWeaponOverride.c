#include "types.h"

typedef struct C {
    u16 h0;
    u16 b0 : 1;
    u16 b1 : 1;
    u16 b2 : 1;
    u16 b3 : 1;
    u16 b4 : 1;
    u16 b5 : 1;
    u16 b6 : 1;
    u16 b7 : 1;
    u16 b8 : 1;
    u16 b9 : 1;
    u16 b10 : 1;
    u16 b11 : 1;
    u16 b12 : 1;
} C;

extern void MI_CpuCopy8(void *, void *, u32);
extern void Unit_ClearEquippedWeapons(void *);
extern s32 Battle_ResolveActionResults(void *, void *, void *, void *, u8, u8, u16, u32, u32, u32, u32, u32, u32, u32);
extern u32 Battle_GetActionResultList(void *);
extern u32 Battle_GetNextActionResultNode(void *, u32);
extern void Battle_DeferSuccessorsOfMarkedUnitResults(u32);

s32 Battle_ResolveActionWithWeaponOverride(void *a, void *b, C *c, u8 *d, u8 e, u8 f, u16 g, u32 h, u32 i, u32 j, u32 k, u32 l, u32 m, u32 n)
{
    u8 buf[10];
    s32 r;
    u32 p;
    MI_CpuCopy8(d + 0x44, buf, 10);
    if (c->b12) Unit_ClearEquippedWeapons(d);
    r = Battle_ResolveActionResults(a, b, c, d, e, f, g, h, i, j, k, l, m, n);
    if (c->b12) MI_CpuCopy8(buf, d + 0x44, 10);
    p = Battle_GetActionResultList(a);
    if (p != 0) {
        goto cond;
    body:
        p = Battle_GetNextActionResultNode(a, p);
    cond:
        if (Battle_GetNextActionResultNode(a, p) != 0) goto body;
        Battle_DeferSuccessorsOfMarkedUnitResults(p);
    }
    return r;
}
