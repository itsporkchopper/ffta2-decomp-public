#include "types.h"
extern s32 BattleResult_HasAnyOutcomeFlag(u8 *o, s32 n, u32 mask);
s32 BattleResult_HasFadeOutRequest(u8 *self, s32 n)
{
    return BattleResult_HasAnyOutcomeFlag(self, n, 0x8000);
}
