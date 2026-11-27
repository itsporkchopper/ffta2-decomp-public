#include "types.h"
extern void MenuWidget_BuildEntryGroupSummaryFromRecords(u32 id, void *o);
u32 func_020f5038(u32 id)
{
    u16 buf[14];
    MenuWidget_BuildEntryGroupSummaryFromRecords(id, buf);
    return buf[1];
}
