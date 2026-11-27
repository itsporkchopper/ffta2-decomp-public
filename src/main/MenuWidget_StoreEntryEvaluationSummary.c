#include "types.h"
typedef struct { u8 lo : 4; u8 f : 3; u8 b1; u8 b2; u8 b3; } R;
extern R *MenuWidget_GetSavedEntryRecord(u32 id);
extern s32 MenuWidget_IsEntryRecordInStatesSevenEightOrTwelve(R *r);
extern void MI_CpuCopy8(void *dst, void *src, u32 n);
void MenuWidget_StoreEntryEvaluationSummary(u32 id, u8 *p, u8 v)
{
    R *r = MenuWidget_GetSavedEntryRecord(id);
    if (MenuWidget_IsEntryRecordInStatesSevenEightOrTwelve(r) == 0) return;
    MI_CpuCopy8(p, &r->b3, 1);
    if (v == 0) return;
    r->f = v;
}
