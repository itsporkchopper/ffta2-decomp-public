#include "types.h"
typedef struct { u8 lo : 4; u8 f : 3; } F;
typedef struct {
    u8 p0;
    u8 n;
    u16 pad;
    u16 ids[8];
    s32 flag : 1;
    u8 st;
} S;
extern F *MenuWidget_GetSavedEntryRecord(u32 id);
extern s32 MenuWidget_IsEntryRecordInStatesFiveSixEightTenToTwelveOrFourteen(F *p);
void MenuWidget_AggregateEntryGroupState(S *o)
{
    s32 i;
    F *q;
    s32 c, a, b;
    o->flag = 0;
    c = 1;
    a = 0;
    b = a;
    i = a;
    goto cond;
body:
    q = MenuWidget_GetSavedEntryRecord(o->ids[i]);
    if (MenuWidget_IsEntryRecordInStatesFiveSixEightTenToTwelveOrFourteen(q) == 0) o->flag = 1;
    switch (q->f) {
    case 2: c = 0; break;
    case 4: a = 1; b = 1; break;
    case 5: a = 1; break;
    case 6: b = 1; break;
    }
    i++;
cond:
    if (i < o->n) goto body;
    if (o->flag != 0) { o->st = 1; return; }
    if (a != 0 && b != 0) { o->st = 4; return; }
    if (a != 0) { o->st = 5; return; }
    if (b != 0) { o->st = 6; return; }
    if (c != 0) o->st = 3; else o->st = 2;
}
