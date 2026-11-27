#include "types.h"

extern u32 MenuWidget_HasEntryMatchingFilter(u32 v);

u32 MenuWidget_IsGridContentChoiceTypeOneAvailable(void)
{
    return MenuWidget_HasEntryMatchingFilter(0x40000000);
}
