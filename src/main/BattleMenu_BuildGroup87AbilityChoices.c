#include "types.h"
extern s32 BattleMenu_BuildAbilityChoicesByMode(u8 *self, u8 *a, u8 *b, s32 c);
extern struct { u32 pad[1]; u32 f4; } gBattleMenuRetainedChoiceState;
extern u32 Msg_GetString(u32 a, s32 b, s32 c);
s32 BattleMenu_BuildGroup87AbilityChoices(u8 *self, u8 *a, u8 *b)
{
    s32 r;
    *(u32 *)(self + 0x5b0) = 0x57;
    r = BattleMenu_BuildAbilityChoicesByMode(self, a, b, 0);
    *(u32 *)(a + 0) = 2;
    *(u32 *)(a + 0x34) = Msg_GetString((u16)(gBattleMenuRetainedChoiceState.f4 + 0x3b8 + 0x800), 0, 0);
    return r;
}
