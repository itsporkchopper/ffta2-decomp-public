#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern s32 Battle_GetContext(void);
extern const char data_0211c634[];
extern s32 Unit_FindAdjacentGeneratedReplacementTarget(s32);
s32 ScriptBuiltin_FindAdjacentGeneratedReplacementTarget(S *s)
{
    s32 a;
    ScriptVm_ReadArguments(s, data_0211c634, &a);
    s->f208 = Unit_FindAdjacentGeneratedReplacementTarget(a);
    return 2;
}
