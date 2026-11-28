#include "types.h"
extern u8 gHelpWindowMessageFlagNineSourceStorage[];
void HelpWindow_SetMessageWindowFlagNine(u8 messageWindowFlagNine)
{
    gHelpWindowMessageFlagNineSourceStorage[0] = messageWindowFlagNine;
}
