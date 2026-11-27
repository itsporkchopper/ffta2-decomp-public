#include "types.h"
#pragma opt_lifetimes off
#pragma opt_propagation off

typedef struct { u8 b[4]; } T4;
typedef struct { u8 pad[0xc]; void (*cb)(u32); } Obj;
typedef struct { u8 pad[0x7c]; void *f7c; } Win;
typedef struct { u8 pad0; u8 b1; u16 h2; } Ent4;

extern u8 *gAuctionSub;
extern T4 gAuctionFirstBidderSlotValue0;

extern Win *UiObj_Create(u32, u32, void *, u32);
extern void UiObj_SetHitTestEnabled(void *, u32);
extern u8 *Auction_GetActionChoiceData(u32);
extern void Obj_ShowMessageAndWaitForClose(void *, u32, u32, u32, u32, u32, u32);
extern s32 Obj_RunMessagePromptAndCompareChoice(void *, u32, u32, u32, u32, u32);
extern void AuctionSub_ApplyDisplayedValueDeduction(void *, u32, u32);
extern void UiObj_RequestDestroy(void *);
extern s32 UiObj_TestRegistryAbsence(void *);
extern s32 AuctionSub_HandleActionChoiceListMessage(void);

s32 AuctionSub_RunActionChoiceList(Obj *a)
{
    Win *h;
    u8 s0, s1, s2, s3;
    s32 res;
    u32 one;
    T4 t;
    u8 x0, x1, x2, x3;

    *(s8 *)(gAuctionSub + 0x3ef) = -1;
    h = UiObj_Create(0, 0x1c4, AuctionSub_HandleActionChoiceListMessage, 0);
    s0 = gAuctionFirstBidderSlotValue0.b[0];
    s1 = gAuctionFirstBidderSlotValue0.b[1];
    s2 = gAuctionFirstBidderSlotValue0.b[2];
    s3 = gAuctionFirstBidderSlotValue0.b[3];
    for (;;) {
        s32 sel = *(s8 *)(gAuctionSub + 0x3ef);
        if (sel >= 0 && sel <= 3) {
            u8 *g;
            Ent4 *p;
            s32 sel2;
            u32 z;
            UiObj_SetHitTestEnabled(h->f7c, 0);
            g = gAuctionSub;
            sel2 = *(s8 *)(g + 0x3ef);
            p = (Ent4 *)(Auction_GetActionChoiceData(0) + 4) + sel2;
            z = 0;
            if (p->h2 > *(s32 *)(g + 0x158)) {
                Obj_ShowMessageAndWaitForClose(a, 0xac19, 0x40, z, 0, 0, 0);
            } else {
                x2 = gAuctionFirstBidderSlotValue0.b[2];
                x0 = gAuctionFirstBidderSlotValue0.b[0];
                x1 = gAuctionFirstBidderSlotValue0.b[1];
                t.b[2] = x2;
                x3 = gAuctionFirstBidderSlotValue0.b[3];
                t.b[0] = x0;
                ((volatile T4 *)&t)->b[1] = x1;
                ((volatile T4 *)&t)->b[3] = x3;
                if (t.b[sel2] >= p->b1) {
                    Obj_ShowMessageAndWaitForClose(a, 0xac18, 0x40, z, 0, 0, 0);
                } else if (Obj_RunMessagePromptAndCompareChoice(a, 0xac1c + sel2, 0x40, z, 0, 0) == 0) {
                    s32 k;
                    AuctionSub_ApplyDisplayedValueDeduction(a, p->h2, 0x64);
                    k = *(s8 *)(gAuctionSub + 0x3ef);
                    t.b[k] = t.b[k] + 1;
                    gAuctionFirstBidderSlotValue0.b[0] = t.b[0];
                    gAuctionFirstBidderSlotValue0.b[1] = t.b[1];
                    gAuctionFirstBidderSlotValue0.b[2] = t.b[2];
                    gAuctionFirstBidderSlotValue0.b[3] = t.b[3];
                }
            }
            *(s8 *)(gAuctionSub + 0x3ef) = -1;
            UiObj_SetHitTestEnabled(h->f7c, 1);
        }
        sel = *(s8 *)(gAuctionSub + 0x3ef);
        if (sel == 4) {
            res = 1;
            break;
        }
        if (sel == 5) {
            UiObj_SetHitTestEnabled(h->f7c, 0);
            *(s8 *)(gAuctionSub + 0x3ef) = -1;
            if (Obj_RunMessagePromptAndCompareChoice(a, 0xac1a, 0x40, 0, 0, 0) == 0) {
                res = 0;
                Obj_ShowMessageAndWaitForClose(a, 0xac1b, 0x40, 0, 0, 0, 0);
                UiObj_SetHitTestEnabled(h->f7c, 1);
                gAuctionFirstBidderSlotValue0.b[0] = s0;
                gAuctionFirstBidderSlotValue0.b[1] = s1;
                gAuctionFirstBidderSlotValue0.b[2] = s2;
                gAuctionFirstBidderSlotValue0.b[3] = s3;
                break;
            }
            UiObj_SetHitTestEnabled(h->f7c, 1);
        }
        a->cb(1);
    }
    UiObj_RequestDestroy(h);
    if (res != 0) {
        UiObj_RequestDestroy(*(void **)(gAuctionSub + 0x44));
    }
    one = 1;
w1:
    if (UiObj_TestRegistryAbsence(h) == 0) {
        a->cb(one);
        goto w1;
    }
    if (res != 0) {
        void *w;
        one = 1;
        w = *(void **)(gAuctionSub + 0x44);
w2:
        if (UiObj_TestRegistryAbsence(w) == 0) {
            a->cb(one);
            goto w2;
        }
        *(u32 *)(gAuctionSub + 0x44) = 0;
    }
    return res;
}
