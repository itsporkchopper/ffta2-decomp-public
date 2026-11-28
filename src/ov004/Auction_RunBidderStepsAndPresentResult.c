#include "types.h"
#pragma opt_lifetimes off

typedef struct {
    u32 w0, w1, w2, w3;
    u16 h4, h5;
    u8 b6, b7;
    u16 pad;
    u32 w6, w7;
    u32 fl;
} C;
typedef struct { u16 a; u16 b; u32 c; u32 h; } E;
typedef struct { s16 s; u16 pad; u32 pad4; u32 pad8; void (*fn)(int); } O;
typedef struct { u32 a; u32 b; u8 *p; } G;
extern G gAuction;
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
extern void Auction_RunBidderStepSequence(O *, int);
extern void Auction_BuildBidderOrderWithRandomTies(void);
extern void Obj_CloseAndDestroy(O *, int *, int);
extern void Auction_QueueSpriteAnimationCommand(u32, int, int, int, int);
extern int Auction_IsSpriteCommandQueueEmpty(u32);
extern void Auction_PresentAndStoreBidderResult(O *, int, int);
extern void Auction_RunScreenFade(O *, int);
extern void Task_Kill(int);


#pragma opt_strength_reduction off
void Auction_RunBidderStepsAndPresentResult(O *o, u32 id, int val)
{
    int h, t;
    u8 buf[16];
    C c;
    E *e = (E *)(gAuction.p + 0xa10);
    int i, j, cnt;

    Msg_CopyRecord((u16)id, buf);
    MI_CpuFill8(&c, 0, 0x24);
    c.w7 = 1;
    c.w0 = 1;
    c.h4 = 0x7fff;
    c.w2 = 0;
    c.w3 = 0;
    c.w6 = 0;
    c.w1 = 0;
    c.fl |= 8;
    c.h5 = 0x30;
    c.fl &= ~1;
    c.fl &= ~2;
    h = Obj_CreateMessageWindow(&c, buf);
    t = Task_Create(6, Auction_DrawColoredQuadTask, 0x800, o->s);
    Auction_WriteFixedOrCopiedSixByTwoTileBlock(1);
    Auction_QueueMainTilemaps();
    o->fn(4);
    Graphics_RequestScreenFadeFromFlags(0, 0x10, 0);
    Obj_RequestOpenById(h);
    for (;;) {
        if (Obj_GetStateById(h) == 2) break;
        o->fn(1);
    }
    for (;;) {
        if (Graphics_IsLastRequestedScreenFadeComplete() != 0) break;
        o->fn(1);
    }
    Auction_ResetBidderCountTransferState(0);
    Auction_RunBidderStepSequence(o, val);
    Auction_BuildBidderOrderWithRandomTies();
    Obj_CloseAndDestroy(o, &h, 0);
    i = 1;
    goto c1;
b1:
    {
        u8 *b = gAuction.p;
        int r = (*(s8 *)(b + 0x900 + 0x24) == *(s8 *)(b + i * 0x118 + 0x127)) ? 0x19 : 4;
        Auction_QueueSpriteAnimationCommand(e[i].h, (u16)r, 2, 0, 1);
    }
    i++;
c1:
    if (i < Auction_GetBidderListCount()) goto b1;
    for (;;) {
        cnt = 1;
        i = 1;
        goto c2;
b2:
        if (Auction_IsSpriteCommandQueueEmpty(e[i].h) == 1) cnt++;
        i++;
c2:
        if (i < Auction_GetBidderListCount()) goto b2;
        if (cnt == Auction_GetBidderListCount()) break;
        o->fn(1);
    }
    Auction_PresentAndStoreBidderResult(o, 1, 0);
    Auction_RunScreenFade(o, 1);
    Task_Kill(t);
}
