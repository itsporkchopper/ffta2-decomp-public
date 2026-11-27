#include "types.h"

typedef struct G {
    u8 pad0[0x100];
    s32 f100;
} G;

extern G *gWorldMapMiniRuntimeState;
extern u8 *Auction_GetSavedState(void);
extern u8 *Auction_GetGroupRecord(void);
extern void WorldMapMini_AddScaledValueSprites(s32, s32, u8 *, s32);

void WorldMapMini_BuildDetailValueSprites(void)
{
    u8 *w = Auction_GetSavedState();
    u8 *base = w + gWorldMapMiniRuntimeState->f100 * 5;
    s32 j;
    s32 k;
    j = k = 0;
    goto cond;
body:
    if (*(s8 *)(base + j + 0x74) != 0) {
        u8 *q = Auction_GetGroupRecord();
        WorldMapMini_AddScaledValueSprites(q[0xa], k, q, 0);
        WorldMapMini_AddScaledValueSprites(q[0xb], k, q, 1);
        WorldMapMini_AddScaledValueSprites(q[0xc], k, q, 2);
        WorldMapMini_AddScaledValueSprites(q[0xd], k, q, 3);
        WorldMapMini_AddScaledValueSprites(q[0xe], k, q, 4);
        WorldMapMini_AddScaledValueSprites(q[0xf], k, q, 5);
        WorldMapMini_AddScaledValueSprites(q[0x10], k, q, 6);
        WorldMapMini_AddScaledValueSprites(q[0x11], k, q, 7);
        k++;
    }
    j++;
cond:
    if (j < 5) goto body;
}
