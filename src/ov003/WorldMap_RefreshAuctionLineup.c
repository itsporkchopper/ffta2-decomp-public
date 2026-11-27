#include "types.h"
#pragma opt_lifetimes off
#pragma opt_loop_invariants off
#pragma opt_strength_reduction off
#pragma opt_common_subs off

typedef struct {
    u8 b0;
    u8 b1;
    u16 h2;
    u8 pad4[4];
    u8 b8, b9, ba, bb;
} E;

typedef struct {
    u8 pad0[0x74];
    u8 tab[8][5];
} G;

extern G *Auction_GetSavedState(void);
extern s32 Auction_TestMappedAssignmentGroupFlag(u32);
extern u32 EventScript_GetSavedEventState(void);
extern s32 Auction_GetAssignmentGroupIndex(u32);
extern E *Auction_GetAssignmentGroupData(s32);
extern s32 WorldMap_IsAreaEntryEnabled(s32);

void WorldMap_RefreshAuctionLineup(u32 a0)
{
    u32 a = a0;
    s32 sel;
    E *e;
    u32 n;
    G *g;
    s32 i;
    s32 j;
    s32 z;

    g = Auction_GetSavedState();
    if (Auction_TestMappedAssignmentGroupFlag(a0) != 0) return;
    n = EventScript_GetSavedEventState();
    sel = Auction_GetAssignmentGroupIndex(a0);
    i = 0;
    goto c4;
b4:
    a = 0;
    e = Auction_GetAssignmentGroupData(i);
    if (i == sel) {
        if (e->h2 != 0) {
            if (n >= e->h2) a = 1;
        }
        if (e->b1 != 0) {
            if (WorldMap_IsAreaEntryEnabled(e->b1) != 0) a = 1;
        }
        if (a != 0) {
            z = 0;
            j = 0;
            goto c3;
        b3:
            g->tab[i][j] = z;
            j++;
        c3:
            if (j < 5) goto b3;
            a = 0;
            if (e->b8 != 0) {
                if (WorldMap_IsAreaEntryEnabled(e->b8) != 0) {
                    g->tab[i][0] = e->b8;
                    a++;
                }
            }
            if (e->b9 != 0) {
                if (WorldMap_IsAreaEntryEnabled(e->b9) != 0) {
                    g->tab[i][a] = e->b9;
                    a++;
                }
            }
            if (e->ba != 0) {
                if (WorldMap_IsAreaEntryEnabled(e->ba) != 0) {
                    g->tab[i][a] = e->ba;
                    a++;
                }
            }
            if (e->bb != 0) {
                if (WorldMap_IsAreaEntryEnabled(e->bb) != 0) {
                    g->tab[i][a] = e->bb;
                }
            }
        }
    }
    i++;
c4:
    if (i < 8) goto b4;
}
