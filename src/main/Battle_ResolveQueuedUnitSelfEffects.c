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

typedef struct Slot {
    u8 pad[0x38];
} Slot;

typedef struct E {
    u8 pad0[0x10];
    s32 f10;
    u8 pad14[4];
    u16 h18;
    u8 idx : 4;
    u8 hi1a : 4;
    u8 v : 4;
    u8 hi1b : 4;
    u8 pad1c[0x44];
    Slot slots[1];
} E;

typedef struct T {
    u8 pad0[0x1c];
    u32 f1c;
    u32 f20;
    u8 pad24[0x30];
} T;

typedef struct N {
    struct N *next;
    u8 pad4[0xc];
    s32 f10;
} N;

typedef struct C {
    u8 pad0[0x10];
    N *l;
} C;

extern void MI_CpuFill8(void *, u32, u32);
extern u8 *Battle_AppendActionResultNode(void *);
extern u32 UnitType_FindAbilityEntryIndex(u32, u32);
extern E *Battle_AppendUnitResultNode(void *, s32, s32);
extern s32 Unit_GetBattleSlotProperty(s32, s32);
extern s32 Battle_CalculateAbilityEffectResults(void *, void *);
extern u32 Unit_GetStateAnimationId(s32);
extern u32 Unit_GetAbilityResultAnimationId(s32, u32);
extern u32 Unit_GetAbilityEmptyResultAnimationId(s32, u32);
extern void BattleResult_BuildUnitPresentation(void *, void *, void *, s32, u32, u32, u32, u32, u32, s32, u32, u32, u32, void *, u32);

void Battle_ResolveQueuedUnitSelfEffects(void *a, void *b, C *c)
{
    N *n;
    N *nx;
    T *t;
    E *e;
    s32 r;
    u32 q;
    u32 w;
    s32 y, x, y2, x2;
    u16 h;
    s32 owner;
    s32 k;
    Req req;
    u8 buf[0xb0];
    n = c->l;
    if (n == 0) return;
    goto cond;
body:
    nx = n->next;
    MI_CpuFill8(buf, 0, 0xb0);
    t = (T *)Battle_AppendActionResultNode(a);
    ((u8 *)t)[0x35] = 3;
    t->f1c = 0x3b;
    t->f20 = (u16)UnitType_FindAbilityEntryIndex(0x3b, 3);
    e = Battle_AppendUnitResultNode(t, 0, 0);
    e->f10 = n->f10;
    y = Unit_GetBattleSlotProperty(e->f10, 0x2f);
    x = Unit_GetBattleSlotProperty(e->f10, 0x2e);
    y2 = Unit_GetBattleSlotProperty(e->f10, 0x2f);
    x2 = Unit_GetBattleSlotProperty(e->f10, 0x2e);
    owner = e->f10;
    h = (u16)t->f1c;
    MI_CpuFill8(&req, 0, 0x1c);
    req.b12 = x;
    req.b10 = x2;
    req.b13 = y;
    req.b11 = y2;
    req.w14 = 0x1000;
    req.a = (u32)b;
    req.key = owner;
    req.owner = owner;
    req.h0c = h;
    req.f0 = 0;
    req.f1 = 0;
    req.f2 = 0;
    req.f3 = 0;
    req.f4 = 1;
    req.h0e = h;
    r = Battle_CalculateAbilityEffectResults(buf, &req);
    e->v = (u8)Unit_GetBattleSlotProperty(e->f10, 0x30);
    e->h18 = Unit_GetStateAnimationId(e->f10);
    q = Unit_GetAbilityResultAnimationId(e->f10, (u16)t->f1c);
    w = Unit_GetAbilityEmptyResultAnimationId(e->f10, (u16)t->f20);
    {
        u32 i = e->idx;
        e->idx = (u8)(i + 1);
        BattleResult_BuildUnitPresentation(b, &e->slots[i], buf, r, q, w, 0, 0, 0, e->f10, 0, 0, 0, c, 1);
    }
    n = nx;
cond:
    if (n != 0) goto body;
}
