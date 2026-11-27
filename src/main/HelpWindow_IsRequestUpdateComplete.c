#include "types.h"

extern struct { u8 p0; u8 f1; u8 p2[2]; s32 h; s32 w; } gHelpWindowMessageFlagNineSourceStorage;

BOOL HelpWindow_IsRequestUpdateComplete(void)
{
    return gHelpWindowMessageFlagNineSourceStorage.f1 != 0;
}
