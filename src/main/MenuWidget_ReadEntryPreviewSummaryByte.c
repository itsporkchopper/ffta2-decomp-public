#include "types.h"
typedef struct { u8 lo : 4; u8 f : 3; u8 b1; u8 b2; u8 b3; } R;
typedef struct { u8 p[0x29]; u8 b29; } C;
typedef struct { u8 lo : 3; } P;
extern R *MenuWidget_GetSavedEntryRecord(u32 id);
extern s32 MenuWidget_IsEntryRecordInStatesSevenEightOrTwelve(R *r);
extern void MI_CpuCopy8(void *dst, void *src, u32 n);
extern void *SystemData_GetTable(s32 n);
extern C *SystemData_GetMenuEntryDefinition(u32 id);
void MenuWidget_ReadEntryPreviewSummaryByte(u32 id, P *p)
{
    R *r = MenuWidget_GetSavedEntryRecord(id);
    if (MenuWidget_IsEntryRecordInStatesSevenEightOrTwelve(r) == 0) return;
    MI_CpuCopy8(&r->b3, p, 1);
    if (SystemData_GetTable(11) == 0) return;
    p->lo = SystemData_GetMenuEntryDefinition(id)->b29;
}
