#include "types.h"

typedef struct E {
    u16 id;
    u8 pad2[2];
    u8 n;
    u8 f5;
    u8 pad6[2];
    u32 ptr[6];
} E;

extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern void ClanPub_BuildEntrySlotEvaluations(u8 *r, u32 id, u32 *ptrs, u32 cnt);
extern u8 *func_020cbac8(void);
extern u8 *func_020cbab8(void);
extern void ClanPub_BuildEntryEvaluationSummary(u8 *out, u32 id, u8 *ent, u8 *arr, u32 cnt);

void ClanPub_UpdateEntryEvaluation(u8 *a, s32 idx)
{
    s32 off;
    E *e;
    u8 *r;
    u8 *t;
    u8 *q;
    if (a == 0) {
        return;
    }
    off = idx * 0x7c;
    e = (E *)(a + 0xcc + off);
    if (e->id == 0) {
        return;
    }
    r = a + 0xec + off;
    MI_CpuFill8(r, 0, 0x54);
    if (e->n != 0) {
        ClanPub_BuildEntrySlotEvaluations(r, e->id, e->ptr, 6);
        e->f5 = r[0xb];
    }
    a += 0x140;
    MI_CpuFill8(a + off, 0, 6);
    if (e->n == 0) {
        return;
    }
    t = func_020cbac8();
    q = func_020cbab8();
    ClanPub_BuildEntryEvaluationSummary(a + off, e->id, r, t, q != 0 ? q[1] : 0);
}
