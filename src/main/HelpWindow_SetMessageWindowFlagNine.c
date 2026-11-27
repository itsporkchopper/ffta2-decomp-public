#include "types.h"
extern u8 gHelpWindowMessageFlagNineSourceStorage[];
void HelpWindow_SetMessageWindowFlagNine(u8 a)
{
    gHelpWindowMessageFlagNineSourceStorage[0] = a;
}
