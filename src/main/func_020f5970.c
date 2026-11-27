#include "types.h"
extern void func_020f21b8();
extern void MenuWidget_BuildEntryGroupSummaryFromRecords(u32, void *);
extern void func_020f448c(u32, s32);
void func_020f5970(u32 x)
{
    u8 buf[0x1c];
    s32 r;
    func_020f21b8();
    r = 0;
    MenuWidget_BuildEntryGroupSummaryFromRecords(x, buf);
    if (buf[0x18] != 2) {
        if (buf[0x18] != 3) goto no;
    }
    r = 1;
no:
    func_020f448c(x, r);
}
