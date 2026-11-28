#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char data_0211dd0c[];
typedef struct { u8 pad[0x9d94]; u32 f; } G;
extern G *Battle_GetContext(void);
s32 BattleScriptNative_SetUnsortedSpritePositionCallbackFlag(void *s)
{
    s32 a;
    ScriptVm_ReadArguments(s, data_0211dd0c, &a);
    if (a != 0) {
        Battle_GetContext()->f &= ~2;
    } else {
        Battle_GetContext()->f |= 2;
    }
    return 2;
}
