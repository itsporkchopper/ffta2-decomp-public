#include "types.h"
extern void func_020e70fc(void);
extern s32 func_020adbe4(void);
extern void MenuGraphics_RebuildStripStatusIconSelections(void);
s32 ScriptBuiltin_RefreshUnitStatusIconSelection(void)
{
    func_020e70fc();
    if (func_020adbe4() != 0) MenuGraphics_RebuildStripStatusIconSelections();
    return 2;
}
