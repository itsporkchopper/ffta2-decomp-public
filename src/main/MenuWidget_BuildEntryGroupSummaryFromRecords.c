#include "types.h"
typedef struct { u8 lo : 4; u8 f : 3; } F;
typedef struct {
    u8 f0;
    u8 n;
    u16 f2;
    u16 ids[8];
    s32 flag : 1;
    u32 f1 : 1;
    u32 pad : 30;
    u8 st;
} S;
typedef struct { u8 a; u8 b; u8 pad[0x60]; u8 c; } C;
extern C *SystemData_GetMenuEntryDefinition(u32 id);
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern F *MenuWidget_GetSavedEntryRecord(u32 id);
extern s32 MenuWidget_IsEntryRecordInStatesFiveSixEightTenToTwelveOrFourteen(F *p);
extern void MenuWidget_AggregateEntryGroupState(S *o);
s32 MenuWidget_BuildEntryGroupSummaryFromRecords(u16 id, S *o)
{
    C *c = SystemData_GetMenuEntryDefinition(id);
    C *d;
    F *q;
    s32 i;
    s32 k;
    MI_CpuFill8(o, 0, 0x1c);
    if (c->b == 0) {
        q = MenuWidget_GetSavedEntryRecord(id);
        o->n = 1;
        o->f2 = id;
        o->ids[0] = id;
        o->flag = MenuWidget_IsEntryRecordInStatesFiveSixEightTenToTwelveOrFourteen(q) == 0;
        o->st = q->f;
        return 1;
    }
    o->f0 = c->b;
    k = -1;
    o->f1 = c->c != 0;
    i = 0;
    goto cond;
body:
    d = SystemData_GetMenuEntryDefinition((u16)i);
    if (d->b == o->f0) {
        if (o->n < 8) o->ids[o->n] = i;
        if (d->a != 5) {
            o->f2 = i;
            k = o->n;
        }
        o->n++;
    }
    i++;
cond:
    if (i < 0x200) goto body;
    if (k != 0) {
        o->ids[k] = o->ids[0];
        o->ids[0] = o->f2;
    }
    MenuWidget_AggregateEntryGroupState(o);
    return o->n;
}
