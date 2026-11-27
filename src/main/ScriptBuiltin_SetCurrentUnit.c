#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern s32 Battle_GetContext(void);
extern const char data_0211c60c[];
s32 ScriptBuiltin_SetCurrentUnit(S *s)
{
    ScriptVm_ReadArguments(s, data_0211c60c, Battle_GetContext() + 0xc918);
    return 2;
}
