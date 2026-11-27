#include "types.h"
typedef struct { u8 type; } T;
extern struct { s8 b0; u8 pad; s16 h2; u16 h4; } gMenuWidgetEntryResultCountersAndLastEntryId;
extern s32 SystemData_GetTable(s32);
extern T *func_020cb288(u32);
extern T *func_020f21b8(u32);
extern s32 func_020f222c(T *);
#pragma opt_common_subs off
void MenuWidget_RecountTypeOneAndTwoStateFilteredEntries(void)
{
    u32 i;
    u16 n = 0;
    T *a;
    T *b;
    if (SystemData_GetTable(0xb) == 0) return;
    i = 0;
    goto cond;
body:
    {
        a = func_020cb288((u16)i);
        b = func_020f21b8((u16)i);
        if (a != 0 && b != 0) {
            if (a->type != 1) { if (a->type != 2) goto skip; }
            if (func_020f222c(b) != 0) n = n + 1;
skip:;
        }
    }
    i++;
cond:
    if ((s32)i < 0x200) goto body;
    gMenuWidgetEntryResultCountersAndLastEntryId.h2 = n;
}
