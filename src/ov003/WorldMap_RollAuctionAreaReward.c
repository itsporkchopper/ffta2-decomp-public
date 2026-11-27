#include "types.h"
extern u8 *Auction_GetSavedState(void);
extern u16 *Auction_GetAreaRewardData(u32 a);
extern s32 SaveData_GetFlag(u16 a);
extern u32 Rand_NextU32(u32 a);
extern u64 _u32_div_f(u32 a, u32 b);

#define ADD(o)                                   \
    if (p[(o) + 1] == 0) {                       \
        buf[n++] = p[o];                         \
    } else if (SaveData_GetFlag(p[(o) + 1]) != 0) { \
        buf[n++] = p[o];                         \
    }

void WorldMap_RollAuctionAreaReward(u32 idx)
{
    u16 *base = (u16 *)(Auction_GetSavedState() + 0x2c);
    u16 *p;
    u16 buf[8];
    s32 n;
    base[idx] = 0;
    if (idx == 0) {
        return;
    }
    p = Auction_GetAreaRewardData(idx);
    n = 0;
    ADD(0)
    ADD(2)
    ADD(4)
    ADD(6)
    ADD(8)
    ADD(10)
    ADD(12)
    ADD(14)
    base[idx] = buf[(u32)(_u32_div_f(Rand_NextU32(0), n) >> 32)];
}
