#include "types.h"

extern u32 MenuWidget_HasEntryMatchingFilter(u32 filterFlags);

u32 MenuWidget_IsGridContentChoiceTypeOneAvailable(void)
{
    return MenuWidget_HasEntryMatchingFilter(0x40000000);
}
