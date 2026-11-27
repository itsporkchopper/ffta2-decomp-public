#include "types.h"
extern u8 gHelpWindowMessageFlagNineSourceStorage[];
s32 HelpWindow_IsCreated(void)
{
    return *(s32 *)(gHelpWindowMessageFlagNineSourceStorage + 8) != -1;
}
