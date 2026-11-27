#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern s32 Battle_GetContext(void);
extern const char data_0211c5ac[];
s32 ScriptBuiltin_HasRecordedNonzeroBattleScriptReturn(S *s)
{
    s32 a;
    ScriptVm_ReadArguments(s, data_0211c5ac, &a);
    s->f208 = (*(u32 *)(Battle_GetContext() + 0xc930) & 8) ? 1 : 0;
    return 2;
}
