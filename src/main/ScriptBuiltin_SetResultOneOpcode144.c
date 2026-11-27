#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern s32 Battle_GetContext(void);
extern s32 ScriptBuiltin_ReturnOneForOpcode144(void);
s32 ScriptBuiltin_SetResultOneOpcode144(S *s)
{
    s->f208 = ScriptBuiltin_ReturnOneForOpcode144();
    return 2;
}
