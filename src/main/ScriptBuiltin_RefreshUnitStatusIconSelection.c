#include "types.h"
extern void UnitActor_RequestStatusIconSelectionRebuild(void);
extern s32 func_020adbe4(void);
extern void MenuGraphics_RebuildStripStatusIconSelections(void);
s32 ScriptBuiltin_RefreshUnitStatusIconSelection(void)
{
    UnitActor_RequestStatusIconSelectionRebuild();
    if (func_020adbe4() != 0) MenuGraphics_RebuildStripStatusIconSelections();
    return 2;
}
