#include "types.h"

typedef struct Req {
    u32 a;
    u32 key;
    u32 owner;
    u16 h0c;
    u16 h0e;
    u8 b10;
    u8 b11;
    u8 b12;
    u8 b13;
    u32 w14;
    u32 f0 : 1;
    u32 f1 : 1;
    u32 f2 : 1;
    u32 f3 : 1;
    u32 f4 : 1;
} Req;

typedef struct Loc {
    u8 pad[8];
    u8 x;
    u8 y;
} Loc;

typedef struct Ent {
    u8 pad0[0x10];
    u32 owner;
    u8 pad14[0x50];
    u16 f64;
    u8 pad66[0xe8];
    s16 f14e;
    u8 pad150[0x24];
    u8 f174;
    u8 f175;
} Ent;

extern Loc *Unit_GetProperty(u32, u32);
extern s32 Map_IsTileCellValid(u32, u32);
extern s32 Map_GetMaskedTileFlags(u32, u32);
extern void Unit_SetFlag(u32, u32, u32);
extern s32 Unit_GetBattleSlotProperty(s32, s32);
extern void MI_CpuFill8(void *, u32, u32);
extern void Battle_CalculateAbilityEffectResults(void *, void *);

s32 Battle_ApplyUnitResultTileDisplacement(u32 a, Ent *e, s32 key, s8 dx, s32 pdy)
{
    u8 *q;
    Loc *p;
    struct {
        Req r;
        u8 buf[0xb0];
    } w;
    e->f64 |= 0x400;
    p = Unit_GetProperty(e->owner, 1);
    p->x += dx;
    p->y += *(s8 *)&pdy;
    q = (u8 *)e + 0x60;
    q[0x114] = p->x;
    q[0x115] = p->y;
    if (Map_IsTileCellValid(p->x, p->y) == 0 || (Map_GetMaskedTileFlags(p->x, p->y) & 4) != 0) {
        u8 x, y;
        u32 owner;
        s32 t, u;
        *(s16 *)(q + 0xee) = -1;
        Unit_SetFlag(e->owner, 0xe, 0);
        Unit_SetFlag(e->owner, 7, 0);
        Unit_SetFlag(e->owner, 8, 0);
        y = p->y;
        x = p->x;
        t = Unit_GetBattleSlotProperty(key, 0x2f);
        u = Unit_GetBattleSlotProperty(key, 0x2e);
        owner = e->owner;
        MI_CpuFill8(&w.r, 0, 0x1c);
        w.r.h0c = 0xe5;
        w.r.w14 = 0x1000;
        w.r.f0 = 0;
        w.r.f1 = 0;
        w.r.f2 = 0;
        w.r.a = a;
        w.r.f4 = 1;
        w.r.f3 = 1;
        w.r.key = key;
        w.r.h0e = 0xe5;
        w.r.owner = owner;
        w.r.b10 = u;
        w.r.b11 = t;
        w.r.b12 = x;
        w.r.b13 = y;
        Battle_CalculateAbilityEffectResults(w.buf, &w.r);
        Unit_SetFlag(e->owner, 1, 1);
        return 1;
    }
    return 0;
}
