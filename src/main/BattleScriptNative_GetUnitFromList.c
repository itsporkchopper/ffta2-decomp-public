#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char data_0211de00[];
typedef struct S { u8 pad0[0x208]; s32 f208; u8 pad1[0xc4]; u8 *f2d0; } S;
typedef struct T { u8 pad[0x114]; u16 h114; u8 pad2[0xe]; s32 *f124; } T;
s32 BattleScriptNative_GetUnitFromList(S *s)
{
    s32 i;
    T *t = (T *)s->f2d0;
    ScriptVm_ReadArguments(s, data_0211de00, &i);
    if (i >= t->h114) s->f208 = 0; else s->f208 = t->f124[i];
    return 2;
}
