#include "types.h"
extern void UnitActor_RequestStatusIconSelectionRebuild(void);
extern s32 MenuGraphics_GetUnitStripState(void);
extern void MenuGraphics_RebuildStripStatusIconSelections(void);
s32 ScriptBuiltin_RefreshUnitStatusIconSelection(void *vmContext, u32 functionId)
{
    UnitActor_RequestStatusIconSelectionRebuild();
    if (MenuGraphics_GetUnitStripState() != 0) MenuGraphics_RebuildStripStatusIconSelections();
    return 2;
}
