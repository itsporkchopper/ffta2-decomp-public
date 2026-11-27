#include "types.h"
#pragma opt_lifetimes off
#pragma opt_propagation off
#pragma opt_common_subs off

typedef struct G {
    u8 pad0[0x100];
    s32 f100;
    u8 pad104[0x4a8 - 0x104];
    u16 *f4a8;
} G;

extern G *gWorldMapMiniRuntimeState;
extern u8 *Auction_GetSavedState(void);
extern s32 Auction_GetAssignmentGroupIndex(s32);
extern s32 Auction_GetAssignmentGroupFlagMaskOne(s32);
extern s32 Auction_TestMappedAssignmentGroupFlag(s32);
extern s32 Auction_GetAssignedBidder(s32);
extern void WorldMapMini_SetDetailRowPalette(u16 *, s32, s32);

void WorldMapMini_UpdateDetailRowPalettes(void)
{
    //DECL
    u16 *p;
    s32 j;
    s32 x;
    s32 k;
    s32 v;
    u8 *w;
    s32 y;
    s32 id;
    //ENDDECL
    w = Auction_GetSavedState();
    j = k = 0;
    p = gWorldMapMiniRuntimeState->f4a8;
    goto cond;
body:
    id = *(s8 *)(w + gWorldMapMiniRuntimeState->f100 * 5 + 0x74 + j);
    if (id != 0) {
        v = 8;
        x = Auction_GetAssignmentGroupFlagMaskOne(Auction_GetAssignmentGroupIndex(id));
        y = Auction_TestMappedAssignmentGroupFlag(id);
        if (x == 0 || y != 0) {
            if (Auction_GetAssignedBidder(id) == 0x20) {
                v = 9;
            }
        }
        WorldMapMini_SetDetailRowPalette(p, k, v);
        k++;
    }
    j++;
cond:
    if (j < 5) goto body;
}

#pragma opt_lifetimes reset
#pragma opt_propagation reset
#pragma opt_common_subs reset
