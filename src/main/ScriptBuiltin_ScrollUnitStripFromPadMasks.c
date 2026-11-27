#include "types.h"
extern const char data_0211c580[];
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern void MenuGraphics_RequestUnitStripScroll(s32 a);
s32 ScriptBuiltin_ScrollUnitStripFromPadMasks(void *self)
{
    s32 a, b;
    ScriptVm_ReadArguments(self, data_0211c580, &a, &b);
    if (a & 0x100) MenuGraphics_RequestUnitStripScroll(2);
    else if (a & 0x200) MenuGraphics_RequestUnitStripScroll(1);
    else if (b & 0x100) MenuGraphics_RequestUnitStripScroll(4);
    else if (b & 0x200) MenuGraphics_RequestUnitStripScroll(3);
    return 2;
}
