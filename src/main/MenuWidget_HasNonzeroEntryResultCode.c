#include "types.h"
extern void *MenuWidget_GetSavedEntryRecord(u32 id);
extern s32 MenuWidget_HasNonzeroEntryRecordResultCode(void *r);
s32 MenuWidget_HasNonzeroEntryResultCode(u32 id)
{
    if (id >= 0x200) return 0;
    return MenuWidget_HasNonzeroEntryRecordResultCode(MenuWidget_GetSavedEntryRecord(id));
}
