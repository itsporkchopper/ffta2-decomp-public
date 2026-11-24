#include "types.h"
extern u8 data_0211e0ec[];
s32 HelpWindow_IsCreated(void)
{
    return *(s32 *)(data_0211e0ec + 8) != -1;
}
