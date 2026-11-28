#include "types.h"

typedef struct C { u8 pad[0xc]; void (*cb)(s32); } C;
typedef struct B { u8 pad[0x9f]; u8 x : 3; u8 f : 1; } B;
typedef struct G {
    u8 pad0[0x34];
    void *h;
    u8 pad1[4];
    void *v3c;
    void *v40;
    void *v44;
    u8 pad2[0x158 - 0x48];
    u32 v158;
} G;
extern G *gAuctionSub;
extern u16 gAuctionSubChoiceHelpMessageIds[];
extern u16 gAuctionSubChoiceResultMessageIds[];
extern u32 gAuctionChargeAmountArgument;
extern u8 *Auction_GetSavedState(void);
extern void Obj_SetCurrentById(void *);
extern s32 Obj_GetStateById(void *);
extern s32 SaveData_GetFlag(s32);
extern void Sound_PlayMenuEffect(s32);
extern s32 Obj_GetChoiceIndexById(void *);
extern void AuctionSub_SetWindowText(u32, s32);
extern void Obj_ClearCurrentById(void *);
extern void Obj_RequestCloseAndDestroyByIdPointer(void *);
extern void AuctionSub_WaitKeyOrTouch(C *);
extern void AuctionSub_ClearBidderResultFlags(void);
extern void AuctionSub_WaitMessageState(C *, s32);
extern void Obj_SetMessageAutoCloseSuppressedById(void *, s32);
extern s32 Obj_GetWindowChoiceIndexById(void *);
extern void AuctionSub_ApplyDisplayedValueDeduction(C *, u32, s32);
extern void *AuctionSub_CreateThreeChoiceWindow(s32);
extern void UiObj_RequestDestroy(void *);
extern s32 UiObj_TestRegistryAbsence(void *);
extern s32 AuctionSub_GetCurrentAssignmentGroupFlagMaskOne(void);

s32 AuctionSub_RunThreeChoiceWindow(C *c, s32 d, void *h, ...)
{
    struct B *B = (struct B *)Auction_GetSavedState();
    s32 s, prev, r4;
    void *p;
again:
    Obj_SetCurrentById(h);
    prev = d - 1;
    for (;;) {
        s = Obj_GetStateById(h);
        if (s == 7) break;
        if (s == 9) {
            if (SaveData_GetFlag(0x4a) == 0) {
                Sound_PlayMenuEffect(10);
                c->cb(1);
                continue;
            }
            Sound_PlayMenuEffect(4);
            d = 4;
            break;
        }
        d = Obj_GetChoiceIndexById(h);
        if (d != prev) {
            prev = d;
            AuctionSub_SetWindowText(gAuctionSubChoiceHelpMessageIds[d], 1);
        }
        c->cb(1);
    }
    Obj_ClearCurrentById(h);
    Obj_RequestCloseAndDestroyByIdPointer(&h);
    if (SaveData_GetFlag(0x4a) == 0) {
        AuctionSub_SetWindowText(0xac51, 1);
    } else {
        AuctionSub_SetWindowText(gAuctionSubChoiceResultMessageIds[d], 1);
    }
w1:
    if (Obj_GetStateById(h) != 6) {
        c->cb(1);
        goto w1;
    }
    AuctionSub_WaitKeyOrTouch(c);
    if (SaveData_GetFlag(0x4a) == 0) {
        AuctionSub_ClearBidderResultFlags();
        AuctionSub_SetWindowText(0xac02, 1);
        AuctionSub_WaitKeyOrTouch(c);
        AuctionSub_WaitMessageState(c, 6);
    } else if (d == 0) {
        Obj_SetMessageAutoCloseSuppressedById(gAuctionSub->h, 1);
        AuctionSub_SetWindowText(0xac01, 1);
        for (;;) {
            s = Obj_GetStateById(gAuctionSub->h);
            if (s == 7) {
                s32 t = Obj_GetChoiceIndexById(gAuctionSub->h);
                if (t == Obj_GetWindowChoiceIndexById(gAuctionSub->h)) r4 = 0;
                else r4 = 1;
                break;
            }
            if (s == 9) {
                r4 = 1;
                break;
            }
            c->cb(1);
        }
        Obj_SetMessageAutoCloseSuppressedById(gAuctionSub->h, 0);
        if (r4 == 0) {
            if (gAuctionSub->v158 < gAuctionChargeAmountArgument) {
                AuctionSub_SetWindowText(0xac03, 1);
                r4 = 1;
            } else {
                AuctionSub_ClearBidderResultFlags();
                AuctionSub_SetWindowText(0xac02, 1);
                AuctionSub_ApplyDisplayedValueDeduction(c, gAuctionChargeAmountArgument, 10);
            }
        } else {
            AuctionSub_SetWindowText(0xac04, 1);
        }
        AuctionSub_WaitKeyOrTouch(c);
        if (r4 == 1) {
            h = AuctionSub_CreateThreeChoiceWindow(d);
            goto again;
        }
        AuctionSub_WaitMessageState(c, 6);
    } else {
        AuctionSub_WaitMessageState(c, 6);
    }
    gAuctionSub->h = (void *)-1;
    if (d != 0 || B->f == 0) {
        if (gAuctionSub->v44 != 0) UiObj_RequestDestroy(gAuctionSub->v44);
    }
    if (gAuctionSub->v3c != 0) UiObj_RequestDestroy(gAuctionSub->v3c);
    if (AuctionSub_GetCurrentAssignmentGroupFlagMaskOne() != 0) {
        if (gAuctionSub->v40 != 0) UiObj_RequestDestroy(gAuctionSub->v40);
    }
    if (d != 0 || B->f == 0) {
        p = gAuctionSub->v44;
        if (p != 0) {
            wl1:
            if (UiObj_TestRegistryAbsence(p) == 0) {
                c->cb(1);
                goto wl1;
            }
            gAuctionSub->v44 = 0;
        }
    }
    p = gAuctionSub->v3c;
    if (p != 0) {
        wl2:
        if (UiObj_TestRegistryAbsence(p) == 0) {
            c->cb(1);
            goto wl2;
        }
        gAuctionSub->v3c = 0;
    }
    if (AuctionSub_GetCurrentAssignmentGroupFlagMaskOne() != 0) {
        p = gAuctionSub->v40;
        if (p != 0) {
            wl3:
            if (UiObj_TestRegistryAbsence(p) == 0) {
                c->cb(1);
                goto wl3;
            }
            gAuctionSub->v40 = 0;
        }
    }
    return d;
}
