#include "types.h"
#pragma opt_loop_invariants off
#pragma opt_strength_reduction off
typedef struct { u32 a : 12; u32 c : 10; u32 d : 2; u32 e : 8; } B;
typedef struct { u16 list[8]; B b[4]; } O;
typedef struct { u16 a, c; u8 d, e; } G;
typedef struct { u8 p[0x34]; G g[4]; } T;
typedef struct { u16 h0, h2; u16 l[8]; u32 f; u32 x; } W;
extern T *SystemData_GetMenuEntryDefinition(u32 id);
extern void MI_CpuFill8(void *p, s32 v, u32 n);
extern s32 MenuWidget_BuildEntryGroupSummaryFromRecords(u32 id, W *w);
void MenuWidget_PackEntryGroupSaveOperations(u32 id, O *o)
{
    W w;
    T *t;
    s32 n, j, i;
    t = SystemData_GetMenuEntryDefinition(id);
    MI_CpuFill8(o, 0, 0x24);
    n = MenuWidget_BuildEntryGroupSummaryFromRecords(id, &w);
    o->list[0] = w.h2;
    i = j = 1;
    goto c0;
b0:
    {
        u16 v = w.l[i];
        i++;
        if (w.h2 != v) { o->list[j] = v; j++; }
    }
c0:
    if (i < n) goto b0;
    o->b[0].a = t->g[0].a;
    o->b[0].c = t->g[0].c;
    o->b[0].d = t->g[0].d;
    o->b[0].e = t->g[0].e;
    o->b[1].a = t->g[1].a;
    o->b[1].c = t->g[1].c;
    o->b[1].d = t->g[1].d;
    o->b[1].e = t->g[1].e;
    o->b[2].a = t->g[2].a;
    o->b[2].c = t->g[2].c;
    o->b[2].d = t->g[2].d;
    o->b[2].e = t->g[2].e;
    o->b[3].a = t->g[3].a;
    o->b[3].c = t->g[3].c;
    o->b[3].d = t->g[3].d;
    o->b[3].e = t->g[3].e;
}
