#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char data_0211dcac[];
extern s32 Map_GetSurfaceHeightAtWorldPosition(s16, s16);
typedef struct { u8 pad[0x208]; s32 f208; } S;
s32 BattleScriptNative_GetSurfaceHeightAtWorldPosition(S *s)
{
    s32 a, b;
    ScriptVm_ReadArguments(s, data_0211dcac, &a, &b);
    s->f208 = Map_GetSurfaceHeightAtWorldPosition(a, b);
    return 2;
}
