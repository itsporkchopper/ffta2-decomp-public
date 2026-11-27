#include "types.h"

typedef struct {
    u8 pad0[0xa];
    u8 b0a, b0b, b0c;
    u8 pad0d[0x3a - 0xd];
    u8 p0 : 2;
    u8 f2 : 1;
    u8 f3 : 1;
    u8 pad3b[0x3c - 0x3b];
} Q;

extern s32 ResourceLoad_GetEntryDataHeader(void);
extern Q *ResourceLoad_GetEntryTemplateData(void);
extern s32 EventScript_GetEntryDataHeaderValue(s32 a);
extern s32 Unit_FindOrCreateFromEventTemplate(u32 i, u32 b, u32 c, u32 d, u32 e);
extern void BattleMapObject_CreateFromPackedEntryTable(s32 p);

#pragma opt_common_subs off
#pragma opt_loop_invariants off
s32 EventScript_PlaceTemplateUnitsAndObjects(u32 a)
{
    s32 p;
    Q *q;
    s32 i;
    s32 n;
    s32 fl;

    p = ResourceLoad_GetEntryDataHeader();
    q = ResourceLoad_GetEntryTemplateData();
    fl = 0;
    if (p == 0 || q == 0) {
        return 0;
    }
    n = EventScript_GetEntryDataHeaderValue(2);
    i = 0;
    goto cond;
body:
    if ((a & 0x3f) == 0) {
        if (q->f2) goto next;
    } else {
        if (q->f3 == 0) goto next;
    }
    Unit_FindOrCreateFromEventTemplate((u8)i, a, q->b0a, q->b0b, q->b0c);
    fl = 1;
next:
    i++;
    q++;
cond:
    if (i < n) goto body;
    if (fl != 0 && (a & 0x3f) == 0) {
        BattleMapObject_CreateFromPackedEntryTable(p);
    }
    return fl;
}
