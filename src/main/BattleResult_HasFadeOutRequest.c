#include "types.h"
extern s32 BattleResult_HasAnyOutcomeFlag(u8 *o, s32 n, u32 mask);
s32 BattleResult_HasFadeOutRequest(u8 *o, s32 n)
{
    return BattleResult_HasAnyOutcomeFlag(o, n, 0x8000);
}
