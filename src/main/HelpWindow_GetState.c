#include "types.h"
extern u8 gHelpWindowMessageFlagNineSourceStorage[];
extern s32 Obj_GetStateById(s32);
s32 HelpWindow_GetState(void)
{
    return Obj_GetStateById(*(s32 *)(gHelpWindowMessageFlagNineSourceStorage + 8));
}
