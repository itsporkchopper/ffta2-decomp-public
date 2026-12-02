#include "auction_state.h"
#pragma opt_lifetimes off

typedef struct {
    u32 w0, w1, w2, w3;
    u16 h4, h5;
    u8 b6, b7;
    u16 pad;
    u32 w6, w7;
    u32 fl;
} C;
typedef struct { s16 taskOrderId; u16 pad; u32 pad4; u32 pad8; void (*yieldCallback)(int); } BidderStepsTaskContextView;
extern AuctionControl gAuction;
extern void Auction_DrawColoredQuadTask(void);

extern void Msg_CopyRecord(u32, void *);
extern void MI_CpuFill8(void *, int, int);
extern int Obj_CreateMessageWindow(C *, void *);
extern void Obj_RequestOpenById(int);
extern int Obj_GetStateById(int);
extern int Auction_GetBidderListCount(void);
extern int Task_Create(int, void *, int, int);
extern void Auction_WriteFixedOrCopiedSixByTwoTileBlock(int);
extern void Auction_QueueMainTilemaps(void);
extern void Graphics_RequestScreenFadeFromFlags(int, int, int);
extern int Graphics_IsLastRequestedScreenFadeComplete(void);
extern void Auction_ResetBidderCountTransferState(int);
extern void Auction_RunBidderStepSequence(BidderStepsTaskContextView *, int);
extern void Auction_BuildBidderOrderWithRandomTies(void);
extern void Obj_CloseAndDestroy(BidderStepsTaskContextView *, int *, int);
extern void Auction_QueueSpriteAnimationCommand(AuctionSpriteContext *, int, int, int, int);
extern int Auction_IsSpriteCommandQueueEmpty(AuctionSpriteContext *);
extern void Auction_PresentAndStoreBidderResult(BidderStepsTaskContextView *, int, int);
extern void Auction_RunScreenFade(BidderStepsTaskContextView *, int);
extern void Task_Kill(int);


#pragma opt_strength_reduction off
void Auction_RunBidderStepsAndPresentResult(BidderStepsTaskContextView *taskContext, u32 messageId, int val)
{
    int messageWindowId, colorQuadTask;
    u8 messageRecord[16];
    C windowParameters;
    AuctionBidderSpriteState *spriteStates = gAuction.runtime->spriteStates;
    int i, j, emptyQueueCount;

    Msg_CopyRecord((u16)messageId, messageRecord);
    MI_CpuFill8(&windowParameters, 0, 0x24);
    windowParameters.w7 = 1;
    windowParameters.w0 = 1;
    windowParameters.h4 = 0x7fff;
    windowParameters.w2 = 0;
    windowParameters.w3 = 0;
    windowParameters.w6 = 0;
    windowParameters.w1 = 0;
    windowParameters.fl |= 8;
    windowParameters.h5 = 0x30;
    windowParameters.fl &= ~1;
    windowParameters.fl &= ~2;
    messageWindowId = Obj_CreateMessageWindow(&windowParameters, messageRecord);
    colorQuadTask = Task_Create(6, Auction_DrawColoredQuadTask, 0x800, taskContext->taskOrderId);
    Auction_WriteFixedOrCopiedSixByTwoTileBlock(1);
    Auction_QueueMainTilemaps();
    taskContext->yieldCallback(4);
    Graphics_RequestScreenFadeFromFlags(0, 0x10, 0);
    Obj_RequestOpenById(messageWindowId);
    for (;;) {
        if (Obj_GetStateById(messageWindowId) == 2) break;
        taskContext->yieldCallback(1);
    }
    for (;;) {
        if (Graphics_IsLastRequestedScreenFadeComplete() != 0) break;
        taskContext->yieldCallback(1);
    }
    Auction_ResetBidderCountTransferState(0);
    Auction_RunBidderStepSequence(taskContext, val);
    Auction_BuildBidderOrderWithRandomTies();
    Obj_CloseAndDestroy(taskContext, &messageWindowId, 0);
    i = 1;
    goto c1;
b1:
    {
        AuctionRuntime *runtime = gAuction.runtime;
        int animationId = (runtime->bidderOrder[0].bidderId == runtime->bidders[i].bidderId) ? 0x19 : 4;
        Auction_QueueSpriteAnimationCommand(spriteStates[i].contextHandle, (u16)animationId, 2, 0, 1);
    }
    i++;
c1:
    if (i < Auction_GetBidderListCount()) goto b1;
    for (;;) {
        emptyQueueCount = 1;
        i = 1;
        goto c2;
b2:
        if (Auction_IsSpriteCommandQueueEmpty(spriteStates[i].contextHandle) == 1) emptyQueueCount++;
        i++;
c2:
        if (i < Auction_GetBidderListCount()) goto b2;
        if (emptyQueueCount == Auction_GetBidderListCount()) break;
        taskContext->yieldCallback(1);
    }
    Auction_PresentAndStoreBidderResult(taskContext, 1, 0);
    Auction_RunScreenFade(taskContext, 1);
    Task_Kill(colorQuadTask);
}
