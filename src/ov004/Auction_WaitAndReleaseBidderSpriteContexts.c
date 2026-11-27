#include "types.h"
#pragma opt_common_subs off
#pragma opt_lifetimes off

typedef struct { u32 a; u32 b; u8 *p; } G;
extern G gAuction;
typedef struct { u32 pad[3]; void (*yieldCallback)(int); } A;
typedef struct {
    u16 currentAnimationId;
    u16 requestedAnimationId;
    u8 c;
    u8 d;
    u16 pad;
    s32 contextHandle;
} E;

extern int Auction_GetBidderListCount(void);
extern int Auction_IsSpriteCommandQueueEmpty(s32);
extern void Auction_ReleaseSpriteContext(s32);

#pragma opt_strength_reduction off
void Auction_WaitAndReleaseBidderSpriteContexts(A *task)
{
/*D*/
    u8 *contextHandleFields;
    u8 *releaseHandleFields;
    int done;
    int off;
    int liveContextCount;
    E *spriteStates = (E *)(gAuction.p + 0xa10);
    int i;
/*E*/

    i = liveContextCount = 0;
    goto c1;
b1:
    if (spriteStates[i].contextHandle != 0) liveContextCount++;
    i++;
c1:
    if (i < Auction_GetBidderListCount()) goto b1;
    contextHandleFields = (u8 *)spriteStates + 8;
    for (;;) {
        done = 0;
        i = 0;
        goto c2;
b2:
        if (*(s32 *)(contextHandleFields + i * 12) != 0) {
            if (Auction_IsSpriteCommandQueueEmpty(*(s32 *)(contextHandleFields + i * 12)) == 1) done++;
        }
        i++;
c2:
        if (i < Auction_GetBidderListCount()) goto b2;
        if (done == liveContextCount) break;
        task->yieldCallback(1);
    }
    i = 0;
    releaseHandleFields = (u8 *)spriteStates + 8;
    goto c3;
b3:
    off = i * 12;
    if (*(s32 *)(releaseHandleFields + off) != 0) Auction_ReleaseSpriteContext(*(s32 *)(releaseHandleFields + off));
    *(s32 *)(releaseHandleFields + off) = 0;
    i++;
c3:
    if (i < Auction_GetBidderListCount()) goto b3;
}
