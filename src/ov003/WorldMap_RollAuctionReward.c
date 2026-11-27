#include "types.h"
#pragma opt_common_subs off

typedef struct { u16 id, flag; } E;

extern u8 *Auction_GetSavedState(void);
extern E *Auction_GetRewardData(s32);
extern s32 SaveData_GetFlag(s32);
extern s32 Rand_NextU32(s32);
extern u32 _u32_div_f(u32, u32);

#define ENT(k) \
    if (p[k].flag == 0) { \
        buf[n] = p[k].id; \
        n++; \
    } else if (SaveData_GetFlag(p[k].flag) != 0) { \
        buf[n] = p[k].id; \
        n++; \
    }

void WorldMap_RollAuctionReward(s32 idx)
{
    u16 buf[8];
    u8 *g;
    E *p;
    s32 n;
    s32 i;
    u32 r;

    g = Auction_GetSavedState();
    *(u16 *)(g + idx * 2 + 0x5c) = 0;
    p = Auction_GetRewardData(idx);
    n = 0;
    ENT(0)
    ENT(1)
    ENT(2)
    ENT(3)
    ENT(4)
    ENT(5)
    ENT(6)
    ENT(7)
    r = Rand_NextU32(0);
    *(u16 *)(g + idx * 2 + 0x5c) = buf[(u32)r % n];
    i = 0;
    goto cond;
body:
    i++;
cond:
    if (i < n) goto body;
    if (i < n) return;
}
