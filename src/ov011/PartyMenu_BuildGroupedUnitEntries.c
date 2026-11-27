#include "types.h"
#pragma opt_strength_reduction off
#pragma opt_loop_invariants off
#pragma opt_common_subs off
#pragma opt_lifetimes off

typedef struct {
    u32 w0;
    u8 pad4[0x6a];
    u8 b6e;
    u8 b6f;
} Item;

typedef struct {
    u8 pad0[4];
    Item *w4;
    Item *item[0x19];
    Item *w6c;
    Item *w70;
    Item *w74;
    u8 pad78[0x607 - 0x78];
    s8 n7;
    s8 n8;
    s8 cur;
    u8 pad60a[0x620 - 0x60a];
    u32 pad_0 : 4;
    u32 f4 : 1;
    u32 f5 : 1;
    u32 f6 : 1;
} Self;

extern u32 PartyMenu_GetInitialSelectedUnit(void);
extern u32 UnitList_CollectUnits(u32, u32, u32 *, u32);
extern void *Mem_AllocFromHeap(s32, s32, s32, s32);
extern void MI_CpuFill8(void *, s32, s32);
extern u32 Unit_GetProperty(u32, s32);
extern u8 Unit_GetBattleSlotProperty(u32, s32);
extern void Array_SortRecordsWithWorkspace(void *, void *, s32, s32, s32 (*)(void *, void *));
extern s32 UnitSort_CompareAssignedNumbers(void *, void *);

static inline void *alloc(s32 sz) {
    s32 ge;
    s32 a = sz;
    ge = sz < 0 ? 0 : (a = sz, 1);
    if (a < 0) {
        a = -a;
    }
    return Mem_AllocFromHeap(5, a, 2, ge);
}

static inline BOOL chk(u32 r, s32 n, u32 m) {
    return (Unit_GetProperty(r, n) & m) != 0;
}

#define FIRSTCOPY(L, src, n) \
    goto L##c; \
    L##b: \
    work.list[k] = src[i]; i++; k++; \
    L##c: \
    if (i < n) goto L##b;

#define COPY(L, src, n) \
    i = 0; \
    goto L##c; \
    L##b: \
    work.list[k] = src[i]; i++; k++; \
    L##c: \
    if (i < n) goto L##b;

void PartyMenu_BuildGroupedUnitEntries(Self *self) {
    struct { u32 stk[25]; struct { u32 A[12]; u32 B[12]; u32 C[12]; } groups; u32 list[24]; } work;
    u32 cur;
    s32 k, i, a, c, b;
    s32 flag;
    Item *p;

    cur = PartyMenu_GetInitialSelectedUnit();
    self->f4 = 1;
    self->f5 = 1;
    self->f6 = 1;
    self->n7 = UnitList_CollectUnits(5, 0, work.list, 0x18);
    self->n8 = self->n7;
    self->w4 = alloc(0x70 * self->n7);
    MI_CpuFill8(self->w4, 0, (s8)self->n7 * 0x70);
    MI_CpuFill8(&work.groups, 0, 0x90);
    i = b = c = a = 0;
    goto cond;
body:
    {
        u32 v = work.list[i];
        s32 x = 0;
        s32 y = 0;
        if (chk(v, 8, 1) ? 1 : y) {
        } else if (!chk(v, 8, 4)) {
            y = 1;
        }
        if (y) {
            if (!chk(v, 8, 0x20)) {
                x = 1;
            }
        }
        if (x) {
            work.groups.A[a] = work.list[i];
            a++;
        } else if (chk(work.list[i], 8, 1)) {
            work.groups.B[b] = work.list[i];
            b++;
        } else if (chk(work.list[i], 8, 4)) {
            work.groups.C[c] = work.list[i];
            c++;
        }
    }
    i++;
cond:
    if (i < self->n7) goto body;
    if (a > 1) Array_SortRecordsWithWorkspace(work.stk, work.groups.A, 4, a, UnitSort_CompareAssignedNumbers);
    if (b > 1) Array_SortRecordsWithWorkspace(work.stk, work.groups.B, 4, b, UnitSort_CompareAssignedNumbers);
    if (c > 1) Array_SortRecordsWithWorkspace(work.stk, work.groups.C, 4, c, UnitSort_CompareAssignedNumbers);
    MI_CpuFill8(work.list, 0, 0x60);
    k = 0;
    flag = chk(cur, 8, 1);
    if (flag) {
        i = 0;
        FIRSTCOPY(l1, work.groups.B, b)
        COPY(l2, work.groups.A, a)
        COPY(l3, work.groups.C, c)
    } else if (chk(cur, 8, 4)) {
        i = 0;
        FIRSTCOPY(l4, work.groups.C, c)
        COPY(l5, work.groups.A, a)
        COPY(l6, work.groups.B, b)
    } else {
        i = 0;
        FIRSTCOPY(l7, work.groups.A, a)
        COPY(l8, work.groups.C, c)
        COPY(l9, work.groups.B, b)
    }
    p = self->w4;
    i = 0;
    goto final_cond;
final_body:
    {
        self->item[i] = p;
        p->w0 = work.list[i];
        p->b6e = Unit_GetBattleSlotProperty(p->w0, 0x2e);
        p->b6f = Unit_GetBattleSlotProperty(p->w0, 0x2f);
        if (cur == work.list[i]) {
            self->w70 = p;
            self->w6c = p;
            self->cur = i;
        }
    }
    i++;
    p++;
final_cond:
    if (i < self->n7) goto final_body;
    *(Item * volatile *)&self->w74 = 0;
}
