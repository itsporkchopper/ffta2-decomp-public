#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern s32 UnitList_GetSavedSceneFilterMask(void);
extern s32 UnitList_CollectUnits(s32, s32, s32, s32);
s32 ScriptBuiltin_CountUnitsForCurrentFilter(void *vmContext, u32 functionId)
{
    S *vmView = vmContext;
    vmView->f208 = UnitList_CollectUnits(UnitList_GetSavedSceneFilterMask(), 0, 0, 0x18);
    return 2;
}
