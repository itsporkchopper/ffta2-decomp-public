#include "types.h"
typedef struct { u8 p[3]; u8 b3; } R;
typedef struct { u8 p[0x21]; u8 b21; } T;
extern R *MenuWidget_GetSavedEntryRecord(u32 id);
extern T *SystemData_GetMenuEntryDefinition(u32 id);
extern s32 MenuWidget_IsEntryRecordInStatesSevenEightOrTwelve(R *r);
extern u32 MenuWidget_ExpandEntryMappingSelector(u32 v, u16 *out);
#pragma opt_common_subs off
u32 MenuWidget_FindFirstEntryMappedToValue(u32 id, s32 flag)
{
    u32 n;
    T *t;
    u16 buf[6];
    u16 i;
    u32 k;
    R *r;
    if (id == 0) return 0xffff;
    i = 0;
    goto c0;
b0:
    r = MenuWidget_GetSavedEntryRecord(i);
    t = SystemData_GetMenuEntryDefinition(i);
    if (MenuWidget_IsEntryRecordInStatesSevenEightOrTwelve(r) == 0) {
        if (flag != 0 || r->b3 == t->b21) {
            n = MenuWidget_ExpandEntryMappingSelector(r->b3, buf);
            k = 0;
            goto c1;
b1:
            if (id == buf[k]) return i;
            k++;
c1:
            if ((s32)k < (s32)n) goto b1;
        }
    }
    i++;
c0:
    if (i < 0x200) goto b0;
    return 0xffff;
}
