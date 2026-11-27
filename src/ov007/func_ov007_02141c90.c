#include "types.h"

extern u32 MenuWidget_HasEntryMatchingFilter(u32 v);

u32 func_ov007_02141c90(void)
{
    return MenuWidget_HasEntryMatchingFilter(0x40000000);
}
