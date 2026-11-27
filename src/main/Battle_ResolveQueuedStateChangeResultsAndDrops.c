#include "types.h"

typedef struct N {
    struct N *next;
    u8 pad4[0xc];
    s32 f10;
    u16 h14;
    u16 b0 : 1;
    u16 b1 : 1;
    u16 b2 : 1;
    u16 b3 : 1;
} N;

typedef struct E {
    u8 pad0[0x10];
    s32 f10;
    u8 pad14[4];
    u16 h18;
    u8 b1a;
    u8 b1b;
    u16 h1c;
} E;

typedef struct Z {
    u8 pad0[0x10];
    u16 h10;
    u8 pad12[10];
    u8 b1c;
} Z;

typedef struct C {
    u8 pad0[0xc];
    N *l0c;
    u32 l10;
} C;

extern u8 *Battle_AppendActionResultNode(void *);
extern N *List_Remove(N *, N *);
extern u32 List_Append(u32, void *);
extern s32 Unit_TestFlagSafe(s32, s32);
extern E *Battle_AppendUnitResultNode(void *, s32, s32);
extern void Unit_SetFlag(s32, s32, s32);
extern u32 Unit_GetProperty(s32, s32);
extern u16 BattleCalc_CallFunction(void *, s32, s32, void *, s32);
extern void Inventory_AdjustQuantity(u32, s32);
extern void *Mem_AllocHeap5Tail(u32);
extern void MI_CpuFill8(void *, u32, u32);
extern u8 gBattleQueuedStateChangeDropQueryArgumentFormatStorage[];

static inline BOOL chk400(E *e) { return (Unit_GetProperty(e->f10, 8) & 0x400) != 0; }
static inline BOOL chk1(E *e) { return (Unit_GetProperty(e->f10, 8) & 1) != 0; }

#pragma opt_lifetimes off
#pragma opt_common_subs off
void Battle_ResolveQueuedStateChangeResultsAndDrops(u8 *a, u8 *b, C *c)
{
    u8 *g;
    N *n;
    N *m;
    E *e;
    u8 *t;
    if (c->l0c == 0) return;
    t = Battle_AppendActionResultNode(b);
    t[0x35] = 2;
    n = c->l0c;
    goto c1;
b1:
    if (n->h14 == 2) {
        m = c->l0c;
        goto c2;
    b2:
        if (m != n && n->f10 == m->f10) m->h14 = 3;
        m = m->next;
    c2:
        if (m != 0) goto b2;
    }
    n = n->next;
c1:
    if (n != 0) goto b1;
    n = c->l0c;
    goto c3;
b3:
    m = n->next;
    c->l0c = List_Remove(c->l0c, n);
    if (n->h14 == 3) goto next;
    if (n->h14 == 0 && Unit_TestFlagSafe(n->f10, 1) == 0) goto next;
    e = Battle_AppendUnitResultNode(t, 0, 0);
    e->f10 = n->f10;
    e->h18 = (u8)(n->h14 | ((n->b0 || n->b2) ? 0x80 : 0));
    e->h1c = 0;
    if (n->b0) {
        e->b1b |= 0x80;
        Unit_SetFlag(e->f10, 5, 0);
        c->l10 = List_Append(c->l10, n);
        goto next;
    }
    if ((e->h18 & 0x7f) == 0 && !chk400(e) && chk1(e) && !n->b2) goto work;
    if (!n->b3) goto next;
work:
    e->h1c = BattleCalc_CallFunction(g + 0xc400, 4, 0x4007, gBattleQueuedStateChangeDropQueryArgumentFormatStorage, e->f10);
    if (e->h1c != 0) {
        Inventory_AdjustQuantity(e->h1c, 1);
        n = Mem_AllocHeap5Tail(0x20);
        MI_CpuFill8(n, 0, 0x20);
        ((Z *)n)->h10 = e->h1c;
        ((Z *)n)->b1c = 0;
        *(u32 *)(b + 0x18) = List_Append(*(u32 *)(b + 0x18), n);
    }
next:
    n = m;
c3:
    g = a + 0x6c;
    if (n != 0) goto b3;
}
