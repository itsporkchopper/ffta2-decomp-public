#include "types.h"
extern s32 func_020adbe4(void);
s32 BattleScriptNative_IsUnitSelectionIdle(u8 *s)
{
    if (func_020adbe4() == 1 || func_020adbe4() == 0) *(s32 *)(s + 0x208) = 1;
    else *(s32 *)(s + 0x208) = 0;
    return 2;
}
