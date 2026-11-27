#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char data_0211de5c[];
extern void MenuGraphics_RefreshUnitResourceAndStatusIcons(s32);
s32 func_020da0ac(void *s)
{
    s32 a;
    ScriptVm_ReadArguments(s, data_0211de5c, &a);
    MenuGraphics_RefreshUnitResourceAndStatusIcons(a);
    return 2;
}
