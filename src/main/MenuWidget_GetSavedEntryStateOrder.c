#include "types.h"
extern u8 *MenuWidget_GetSavedEntryRecord(u32 id);
u32 MenuWidget_GetSavedEntryStateOrder(u32 id)
{
    return MenuWidget_GetSavedEntryRecord(id)[2];
}
