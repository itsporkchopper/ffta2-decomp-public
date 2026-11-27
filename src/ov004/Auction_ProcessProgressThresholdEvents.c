#include "types.h"
#pragma opt_lifetimes off
#pragma opt_common_subs off
#pragma opt_loop_invariants off
#pragma opt_strength_reduction off

typedef struct {
    s16 x;
    s16 pad;
    s32 p4;
    s32 p8;
    void (*cb)(s32);
} C;

typedef struct {
    u8 pad[0x95c];
    u8 *lim;
} Gt;

typedef struct {
    u8 pad[8];
    u8 *g;
} Glob;

typedef struct {
    u8 pad[0xa0];
    u8 f0 : 1;
} T;

typedef struct {
    u8 pad[0xa1];
    u8 f0 : 1;
} T1;

extern struct { u8 pad[8]; u8 *g; } gAuction;
extern struct { volatile u32 value; } gAuctionProgressEventMessageId;
extern struct { u32 value; } gAuctionThresholdLabelMessageId;
extern struct { u32 value; } gAuctionChargeAmountArgument;

extern u8 *Auction_GetSavedState(void);
extern s32 EventAudio_GetPlayer(s32);
extern void SndPlayer_FadeVolume(s32, s32, s32);
extern s32 EventAudio_StopPlayer(s32);
extern void EventAudio_UnloadPlayer(s32);
extern s32 EventAudio_LoadMidi(s32);
extern void EventAudio_SetPlayer(s32, s32);
extern s32 SndPlayer_FinishArchiveLoad(s32);
extern void Text_SetPrimaryArgument(u32);
extern void SaveData_AdjustBoundedIntCounter(u32);
extern void Inventory_AdjustQuantity(u32, s32);
extern s32 SaveData_AdjustChargeAmountClamped(s32);
extern s32 Auction_LoadItemIconAndGetBankIndex(C *, u32);
extern void SndPlayer_Start(s32, s32);
extern void Obj_ShowMessageAndWaitForClose(C *, u32, s32, s32, s32, s32, s32);
extern void SndPlayer_Stop(s32);
extern void Auction_ReleaseItemIcon(s32);


void Auction_ProcessProgressThresholdEvents(C *a)
{
    s32 x;
    s32 found = 0;
    s32 i;
    u8 *tbl;
    u8 *lim;
    u32 h;
    u16 spare;
    h = found;
    lim = *(u8 **)(gAuction.g + 0x95c);
    tbl = Auction_GetSavedState();

    i = 0;
    goto c1;
b1:
    if (*(s8 *)(gAuction.g + i + 0xd64) != 0) {
        found = 1;
        goto out1;
    }
    i++;
c1:
    if (i < 10) goto b1;
out1:
    if (found) {
        s32 r = EventAudio_GetPlayer(0);
        if (r != 0) {
            SndPlayer_FadeVolume(r, 0x1e, 0);
            a->cb(0x1e);
w1:
            if (EventAudio_StopPlayer(0) == 0) {
                a->cb(1);
                goto w1;
            }
        }
        EventAudio_UnloadPlayer(0);
        h = EventAudio_LoadMidi(0x2f);
        EventAudio_SetPlayer(0, h);
w2:
        if (SndPlayer_FinishArchiveLoad(h) == 0) {
            a->cb(1);
            goto w2;
        }
    }
    i = 0;
    goto c2;
b2:
    {
        u8 *g2 = gAuction.g;
        if (*(s8 *)(g2 + i + 0xd64) != 0) {
            u32 v;
            switch (i) {
            case 0: tbl[0xa0] |= 0x2; break;
            case 1: tbl[0xa0] |= 0x4; break;
            case 2: tbl[0xa0] |= 0x8; break;
            case 3: tbl[0xa0] |= 0x10; break;
            case 4: tbl[0xa0] |= 0x20; break;
            case 5: tbl[0xa0] |= 0x40; break;
            case 6: tbl[0xa0] |= 0x80; break;
            case 7: ((T1 *)tbl)->f0 = 1; break;
            case 8: tbl[0xa1] |= 0x2; break;
            case 9: tbl[0xa1] |= 0x4; break;
            }
            spare = 0;
            v = 0xac2f;
            switch (lim[1]) {
            case 2:
                *(u8 *)(gAuction.g + 0x8d9d) = 1;
                tbl[0x9f] |= 0x8;
                gAuctionProgressEventMessageId.value = 0x1be2;
                break;
            case 3:
                *(u8 *)(gAuction.g + 0x8d9d) = 1;
                tbl[0x9f] |= 0x10;
                gAuctionProgressEventMessageId.value = 0x1be3;
                break;
            case 4:
                *(u8 *)(gAuction.g + 0x8d9d) = 1;
                tbl[0x9f] |= 0x20;
                gAuctionProgressEventMessageId.value = 0x1be4;
                break;
            case 5:
                *(u8 *)(gAuction.g + 0x8d9d) = 1;
                tbl[0x9f] |= 0x40;
                gAuctionProgressEventMessageId.value = 0x1be5;
                break;
            case 6:
                *(u8 *)(gAuction.g + 0x8d9d) = 1;
                tbl[0x9f] |= 0x80;
                gAuctionProgressEventMessageId.value = 0x1be6;
                break;
            case 7:
                *(u8 *)(gAuction.g + 0x8d9d) = 1;
                ((T *)tbl)->f0 = 1;
                gAuctionProgressEventMessageId.value = 0x1be7;
                break;
            case 9:
                Text_SetPrimaryArgument(*(u16 *)(lim + 2));
                gAuctionProgressEventMessageId.value = 0x1be8;
                SaveData_AdjustBoundedIntCounter(*(u16 *)(lim + 2));
                v = 0xac30;
                break;
            case 8:
                Text_SetPrimaryArgument(*(u16 *)(lim + 2));
                gAuctionProgressEventMessageId.value = 0x1bea;
                Inventory_AdjustQuantity(*(u16 *)(lim + 2), 1);
                spare = *(u16 *)(lim + 2);
                v = 0xac31;
                break;
            case 10: {
                u32 amount = *(u16 *)(lim + 2);
                gAuctionChargeAmountArgument.value = amount;
                gAuctionProgressEventMessageId.value = 0x1be9;
                SaveData_AdjustChargeAmountClamped(amount);
                v = 0xac30;
                break;
            }
            }
            gAuctionThresholdLabelMessageId.value = i + 0x1bd8;
            x = Auction_LoadItemIconAndGetBankIndex(a, spare);
            if (h != 0) {
                SndPlayer_FadeVolume(h, 0, 0x64);
                SndPlayer_Start(h, 0);
            }
            Obj_ShowMessageAndWaitForClose(a, (u16)v, 0x40, 1, 0, 0, 0);
            if (h != 0) {
                SndPlayer_FadeVolume(h, 8, 0);
                a->cb(8);
                SndPlayer_Stop(h);
                a->cb(0x10);
            }
            Auction_ReleaseItemIcon(x);
        }
    }
    i++;
    lim += 4;
c2:
    if (i < 10) goto b2;
    if (found == 0) return;
    {
        s32 r = EventAudio_GetPlayer(0);
        if (r != 0) {
            SndPlayer_FadeVolume(r, 0x1e, 0);
            a->cb(0x1e);
w3:
            if (EventAudio_StopPlayer(0) == 0) {
                a->cb(1);
                goto w3;
            }
        }
        EventAudio_UnloadPlayer(0);
        h = EventAudio_LoadMidi(0x29);
        EventAudio_SetPlayer(0, h);
w4:
        if (SndPlayer_FinishArchiveLoad(h) == 0) {
            a->cb(1);
            goto w4;
        }
        SndPlayer_FadeVolume(h, 0, 0x64);
        SndPlayer_Start(h, 0);
    }
}
