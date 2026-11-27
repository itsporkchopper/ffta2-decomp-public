#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern s32 Battle_GetContext(void);
extern const char data_0211c610[];
extern void Unit_IncrementTurnStartCount(s32);
s32 ScriptBuiltin_RecordUnitTurnStart(S *s)
{
    s32 a;
    ScriptVm_ReadArguments(s, data_0211c610, &a);
    Unit_IncrementTurnStartCount(a);
    *(u32 *)(Battle_GetContext() + 0xc930) &= ~8;
    *(u16 *)(Battle_GetContext() + 0xc93e) = 0;
    return 2;
}
