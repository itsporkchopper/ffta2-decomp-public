#include "types.h"
extern s32 MenuGraphics_GetUnitStripState(void);
s32 BattleScriptNative_IsUnitSelectionIdle(u8 *s)
{
    if (MenuGraphics_GetUnitStripState() == 1 || MenuGraphics_GetUnitStripState() == 0) *(s32 *)(s + 0x208) = 1;
    else *(s32 *)(s + 0x208) = 0;
    return 2;
}
