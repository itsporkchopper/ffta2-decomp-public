#include "types.h"
extern u8 data_0211d38c[];
extern u8 *data_02131168;
extern void ScriptVm_ReadArguments(u32 o, u8 *fmt, u32 *p);
extern void Battle_SortAiAbilityListByMode(u8 *g, u32 a);
s32 ScriptBuiltin_SortAiAbilityList(u32 o)
{
    u32 x;
    ScriptVm_ReadArguments(o, data_0211d38c, &x);
    Battle_SortAiAbilityListByMode(data_02131168, x);
    return 2;
}
