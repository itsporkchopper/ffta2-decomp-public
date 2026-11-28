#include "types.h"
extern s32 MenuGraphics_GetUnitStripState(void);
s32 BattleScriptNative_IsUnitSelectionIdle(void *vmContext, u32 functionId)
{
    u8 *vmView = vmContext;
    if (MenuGraphics_GetUnitStripState() == 1 || MenuGraphics_GetUnitStripState() == 0) *(s32 *)(vmView + 0x208) = 1;
    else *(s32 *)(vmView + 0x208) = 0;
    return 2;
}
