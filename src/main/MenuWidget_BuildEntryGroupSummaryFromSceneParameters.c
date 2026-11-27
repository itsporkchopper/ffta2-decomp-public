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
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern F *MenuWidget_GetSavedEntryRecord(u32 id);
extern s32 MenuWidget_IsEntryRecordInStatesFiveSixEightTenToTwelveOrFourteen(F *p);
extern void MenuWidget_AggregateEntryGroupState(S *o);
s32 MenuWidget_BuildEntryGroupSummaryFromSceneParameters(u16 id, S *o, u16 *src)
{
    F *q;
    s32 i;
    u32 v;
    MI_CpuFill8(o, 0, 0x1c);
    if (src[0] == 0) {
        q = MenuWidget_GetSavedEntryRecord(id);
        o->n = 1;
        o->f2 = id;
        o->ids[0] = id;
        o->flag = MenuWidget_IsEntryRecordInStatesFiveSixEightTenToTwelveOrFourteen(q) == 0;
        o->st = q->f;
        return 1;
    }
    if (((u8 *)src)[0x21] & 8) *(u32 *)((u8 *)o + 0x14) |= 2;
    i = 0;
    goto cond;
body:
    v = src[i];
    if (v == 0) goto done;
    o->ids[o->n] = v;
    o->n++;
    i++;
cond:
    if (i < 8) goto body;
done:
    o->f2 = o->ids[0];
    MenuWidget_AggregateEntryGroupState(o);
    return o->n;
}
