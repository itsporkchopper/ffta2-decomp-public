#include "types.h"
extern u8 *func_020f21b8(u32 id);
u32 MenuWidget_GetSavedEntryDisplayValue(u32 id)
{
    return func_020f21b8(id)[1];
}
