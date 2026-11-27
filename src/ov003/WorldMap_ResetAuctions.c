#include "types.h"
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_loop_invariants off

typedef struct {
    u8 b0;
    u8 b1;
    u16 h2;
    u8 pad4[4];
    u8 b8, b9, ba, bb;
} E;

typedef struct {
    u8 pad0[0x14];
    u8 b14[0x15];
    u8 pad29[0x74 - 0x29];
    u8 tab[8][5];
    u8 pad9c[0x9c - 0x74 - 40];
    u8 f9c;
} G;

extern u8 gAuctionOutcomeSequencePending;
extern u8 gAuctionSubInitialBranchEntered;
extern G *Auction_GetSavedState(void);
extern u8 Auction_GetAssignedBidder(s32);
extern u32 EventScript_GetSavedEventState(void);
extern E *Auction_GetAssignmentGroupData(s32);
extern s32 WorldMap_IsAreaEntryEnabled(s32);
extern void WorldMap_RollAuctionRewards(E *, s32);

void WorldMap_ResetAuctions(void)
{
    s32 a;
    s32 c;
    E *e;
    u32 n;
    G *g;
    s32 i;
    s32 j;

    g = Auction_GetSavedState();
    g->f9c &= ~2;
    g->f9c &= ~4;
    g->f9c &= ~8;
    g->f9c &= ~0x10;
    g->f9c &= ~0x20;
    gAuctionSubInitialBranchEntered = 0;
    gAuctionOutcomeSequencePending = 0;
    i = 0;
    goto c1;
b1:
    g->b14[i] = Auction_GetAssignedBidder(i);
    i++;
c1:
    if (i < 0x15) goto b1;
    j = 0;
    goto c2;
b2:
    i = 0;
    goto c3;
b3:
    g->tab[j][i] = 0;
    i++;
c3:
    if (i < 5) goto b3;
    j++;
c2:
    if (j < 8) goto b2;
    n = EventScript_GetSavedEventState();
    i = 0;
    goto c4;
b4:
    a = 0;
    e = Auction_GetAssignmentGroupData(i);
    if (e->b0 != 0) {
        if (e->h2 != 0) {
            if (n >= e->h2) a = 1;
        }
        if (e->b1 != 0) {
            if (WorldMap_IsAreaEntryEnabled(e->b1) != 0) a = 1;
        }
    }
    if (a != 0) {
        WorldMap_RollAuctionRewards(e, i);
        c = 0;
        if (e->b8 != 0) {
            if (WorldMap_IsAreaEntryEnabled(e->b8) != 0) {
                g->tab[i][0] = e->b8;
                c++;
            }
        }
        if (e->b9 != 0) {
            if (WorldMap_IsAreaEntryEnabled(e->b9) != 0) {
                g->tab[i][c] = e->b9;
                c++;
            }
        }
        if (e->ba != 0) {
            if (WorldMap_IsAreaEntryEnabled(e->ba) != 0) {
                g->tab[i][c] = e->ba;
                c++;
            }
        }
        if (e->bb != 0) {
            if (WorldMap_IsAreaEntryEnabled(e->bb) != 0) {
                g->tab[i][c] = e->bb;
            }
        }
    }
    i++;
c4:
    if (i < 8) goto b4;
}
