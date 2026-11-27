#include "types.h"
extern s32 func_0207638c(u8 *o, s32 n, u32 mask);
s32 BattleResult_HasFadeOutRequest(u8 *o, s32 n)
{
    return func_0207638c(o, n, 0x8000);
}
