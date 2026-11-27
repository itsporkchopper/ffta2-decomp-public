#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern s32 Battle_GetContext(void);
extern const char data_0211c5d8[];
extern s32 func_020adbc0(s32);
s32 ScriptBuiltin_GetUnitSelectionListEntry(S *s)
{
    s32 a;
    ScriptVm_ReadArguments(s, data_0211c5d8, &a);
    s->f208 = func_020adbc0((u8)a);
    return 2;
}
