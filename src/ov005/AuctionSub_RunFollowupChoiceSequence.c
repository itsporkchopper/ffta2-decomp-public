#include "types.h"

typedef struct C { u8 pad[0xc]; void (*cb)(s32); } C;
typedef struct G { u8 pad[0x34]; void *h; } G;
extern G *gAuctionSub;
extern void *AuctionSub_RunPendingOutcomeSequence(void);
extern void *AuctionSub_CreateThreeChoiceWindow(s32);
extern s32 AuctionSub_SelectInfoMessageId(void);
extern void *AuctionSub_PrepareInfoWindowsAndMessage(G *, s32, s32);
extern s32 Obj_GetStateById(void *);
extern s32 AuctionSub_RunThreeChoiceWindow(C *, s32, void *);

s32 AuctionSub_RunFollowupChoiceSequence(C *c, s32 a)
{
    void *p = AuctionSub_RunPendingOutcomeSequence();
    if (p == 0) {
        p = AuctionSub_CreateThreeChoiceWindow(a);
        gAuctionSub->h = AuctionSub_PrepareInfoWindowsAndMessage(gAuctionSub, AuctionSub_SelectInfoMessageId(), 1);
    }
    for (;;) {
        if (Obj_GetStateById(gAuctionSub->h) == 3 && Obj_GetStateById(p) == 3) break;
        c->cb(1);
    }
    return AuctionSub_RunThreeChoiceWindow(c, a, p);
}
