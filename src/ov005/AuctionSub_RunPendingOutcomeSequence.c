#pragma opt_lifetimes off
#pragma opt_strength_reduction off
#include "types.h"

typedef struct { u8 pad[0xc]; void (*cb)(s32); } O;
typedef struct { u8 pad[8]; void *arg; } Task;
typedef struct { u8 b0 : 1; u8 b1 : 1; u8 b2 : 1; u8 b3 : 1; u8 b4 : 1; u8 b5 : 1; u8 b6 : 1; u8 b7 : 1; } Bits;

extern u8 *gAuctionSub;
extern s8 gAuctionOutcomeSequencePending;
extern u8 gAuctionBidderResultFlags[];
extern u8 *Auction_GetSavedState(void);
extern void AuctionSub_RebuildDetailDisplay(s32, s32, s32);
extern s32 AuctionSub_PrepareInfoWindowsAndMessage(u8 *, s32, s32);
extern void AuctionSub_WaitWindowText(O *);
extern void AuctionSub_WaitKeyOrTouch(O *);
extern s32 AuctionSub_GetCurrentAssignmentGroupFlagMaskOne(void);
extern void Auction_SetAssignedBidder(s32, u32);
extern Task *Task_Create(s32, void *, s32, s32);
extern void AuctionSub_RunRowSpriteSequenceTask(void);
extern void AuctionSub_UpdateDetailRowHighlight(s32, s32);
extern void AuctionSub_CopyIndexedTransferBlock(s32);
extern u8 *Auction_GetAssignmentGroupData(s32);
extern s32 EventAudio_GetPlayer(s32);
extern void SndPlayer_FadeVolume(s32, s32, s32);
extern s32 EventAudio_StopPlayer(s32);
extern void EventAudio_UnloadPlayer(s32);
extern s32 EventAudio_LoadMidi(s32);
extern void EventAudio_SetPlayer(s32, s32);
extern s32 SndPlayer_FinishArchiveLoad(s32);
extern void SndPlayer_Start(s32, s32);
extern void AuctionSub_SetWindowText(s32, s32);
extern void Text_SetPrimaryArgument(s32);
extern void Text_SetSecondaryArgument(s32);
extern s32 Text_LoadInlineItemIcon(u16, s32);
extern void Inventory_AdjustQuantity(u16, s32);
extern void Obj_ShowMessageAndWaitForClose(O *, s32, s32, s32, s32, s32, s32);
extern void Text_ReleaseInlineItemIconResources(s32);
extern s32 SaveData_GetByteVariable(s32);
extern s32 Auction_GetAssignmentGroupIndex(s32);
extern s32 Auction_GetAssignmentGroupFlagMaskOne(s32);
extern s32 Auction_GetAssignmentGroupFlagMaskTwo(s32);
extern s32 Auction_GetAssignedBidder(s32);
extern void SaveData_SetFlag(s32, s32);
extern s32 AuctionSub_CreateThreeChoiceWindow(s32);
extern s32 Obj_GetStateById(s32);

/* p8 and k are overwritten before use; their slots preserve allocation. */
s32 AuctionSub_RunPendingOutcomeSequence(O *obj, s32 a1, u8 *p8, s32 k)
{
    s32 s1c[2];
    u8 v18;
    s32 cnt;
    s32 x10 = 0;
    s32 r11;
    s32 i, r4, r5;
    u8 *p;
    Task *t;

    if (gAuctionOutcomeSequencePending == 0) return 0;
    gAuctionOutcomeSequencePending = 0;
    if (*(s32 *)(gAuctionSub + 0x15c) != 0) {
        *(s32 *)(gAuctionSub + 0x15c) = x10;
        AuctionSub_RebuildDetailDisplay(*(s32 *)(gAuctionSub + 0x15c), 1, x10);
    }
    *(s32 *)(gAuctionSub + 0x34) = AuctionSub_PrepareInfoWindowsAndMessage(gAuctionSub, 0xac24, 0);
    AuctionSub_WaitWindowText(obj);
    AuctionSub_WaitKeyOrTouch(obj);
    p8 = Auction_GetSavedState();
    r11 = 0;
    if (AuctionSub_GetCurrentAssignmentGroupFlagMaskOne()) {
        i = 0;
        goto c1;
        b1:
        gAuctionSub[0x3d4 + i] = 1;
        i++;
        c1:
        if (i < 5) goto b1;
    }
    i = 0;
    goto c2;
    b2:
    gAuctionSub[0x3d9 + i] = 0;
    i++;
    c2:
    if (i < 5) goto b2;
    i = 0;
    goto unit_cond;
unit_body:
    {
        s32 id = ((s8 (*)[5])(p8 + 0x74))[*(s32 *)(gAuctionSub + 0x3e8)][i];
        if (id != 0) {
            v18 = p8[id + 0x14];
            Auction_SetAssignedBidder(id, v18);
            s1c[0] = 0;
            s1c[1] = i;
            t = Task_Create(6, AuctionSub_RunRowSpriteSequenceTask, 0x1000, *(s16 *)obj);
            t->arg = s1c;
            AuctionSub_UpdateDetailRowHighlight(i, 1);
            k = 0;
            for (;;) {
                AuctionSub_CopyIndexedTransferBlock(k & 0xf);
                if (s1c[0] != 0) break;
                obj->cb(1);
                if (s1c[0] != 0) break;
                obj->cb(1);
                k++;
                if (k > 0xf) k = 0xf;
            }
            AuctionSub_UpdateDetailRowHighlight(i, 0);
            gAuctionSub[0x3d4 + i] = 0;
            AuctionSub_RebuildDetailDisplay(*(s32 *)(gAuctionSub + 0x15c), 0, 1);
            gAuctionSub[0x3d9 + i] = 1;
            if (v18 == 0x20) r11++;
        }
    }
    i++;
unit_cond:
    if (i < 5) goto unit_body;
    p = Auction_GetAssignmentGroupData(*(s32 *)(gAuctionSub + 0x3e8));
    cnt = 0;
    if (p[8] != 0) cnt++;
    if (p[9] != 0) cnt++;
    if (p[10] != 0) cnt++;
    if (p[11] != 0) cnt++;
    if (cnt == r11) {
        SndPlayer_FadeVolume(EventAudio_GetPlayer(0), 0x1e, 0);
        obj->cb(0x1e);
        w0: if (EventAudio_StopPlayer(0) == 0) { obj->cb(1); goto w0; }
        EventAudio_UnloadPlayer(0);
        r4 = EventAudio_LoadMidi(0x25);
        EventAudio_SetPlayer(0, r4);
        w1: if (SndPlayer_FinishArchiveLoad(r4) == 0) { obj->cb(1); goto w1; }
        SndPlayer_FadeVolume(r4, 0, 0x64);
        SndPlayer_Start(r4, 0);
        obj->cb(0xf0);
        w2: if (EventAudio_StopPlayer(0) == 0) { obj->cb(1); goto w2; }
        EventAudio_UnloadPlayer(0);
        r4 = EventAudio_LoadMidi(0x29);
        EventAudio_SetPlayer(0, r4);
        w3: if (SndPlayer_FinishArchiveLoad(r4) == 0) { obj->cb(1); goto w3; }
        obj->cb(0x1e);
        SndPlayer_FadeVolume(r4, 0, 0x64);
        SndPlayer_Start(r4, 0);
    } else {
        obj->cb(0x3c);
    }
    i = 0;
    goto c3;
    b3:
    gAuctionSub[0x3d4 + i] = 0;
    i++;
    c3:
    if (i < 5) goto b3;
    if (AuctionSub_GetCurrentAssignmentGroupFlagMaskOne()) {
        s32 n = 0;
        i = 0;
        goto reward_count_cond;
reward_count_body:
        if (gAuctionBidderResultFlags[i] != 0) n++;
        i++;
reward_count_cond:
        if (i < 4) goto reward_count_body;
        if (n == 0) {
            AuctionSub_SetWindowText(0xac26, 0);
            AuctionSub_WaitWindowText(obj);
            AuctionSub_WaitKeyOrTouch(obj);
        } else {
            s32 h;
            AuctionSub_SetWindowText(0xac34, 0);
            AuctionSub_WaitWindowText(obj);
            AuctionSub_WaitKeyOrTouch(obj);
            i = 0;
            goto reward_cond;
reward_body:
            if (gAuctionBidderResultFlags[i] != 0) {
                    h = *(u16 *)(p8 + ((s8 (*)[5])(p8 + 0x74))[*(s32 *)(gAuctionSub + 0x3e8)][i] * 2 + 0x2c);
                    Text_SetPrimaryArgument(h);
                    Text_SetSecondaryArgument(1);
                    goto reward_wait_cond;
reward_wait_body:
                    obj->cb(1);
reward_wait_cond:
                    if (Text_LoadInlineItemIcon(h, 0) == 0) goto reward_wait_body;
                    Inventory_AdjustQuantity(h, 1);
                    Obj_ShowMessageAndWaitForClose(obj, 0xac35, 0x58, 0, 0, 0, 0);
                    Text_ReleaseInlineItemIconResources(0);
            }
            i++;
reward_cond:
            if (i < 4) goto reward_body;
            if (cnt == r11) {
                h = *(u16 *)(p8 + *(s32 *)(gAuctionSub + 0x3e8) * 2 + 0x5c);
                Text_SetPrimaryArgument(h);
                goto bonus_wait_cond;
bonus_wait_body:
                obj->cb(1);
bonus_wait_cond:
                if (Text_LoadInlineItemIcon(h, 0) == 0) goto bonus_wait_body;
                Inventory_AdjustQuantity(h, 1);
                Obj_ShowMessageAndWaitForClose(obj, 0xac36, 0x58, 0, 0, 0, 0);
                Text_ReleaseInlineItemIconResources(0);
            }
        }
    } else {
        s32 id = 0xac26;
        if (r11 != 0) {
            if (cnt == r11) {
                if (!((Bits *)(p8 + 0x9f))->b4) {
                    id += 8;
                } else {
                    p = p8 + 0x6c;
                    id += 4;
                    x10 = 1;
                    p[*(s32 *)(gAuctionSub + 0x3e8)] |= 2;
                }
            } else {
                if (r11 == 1) id += 1;
                if (r11 == 2) id = 0xac28;
                if (r11 == 3) id = 0xac29;
            }
        }
        AuctionSub_SetWindowText(id, 0);
        AuctionSub_WaitWindowText(obj);
        AuctionSub_WaitKeyOrTouch(obj);
        if (((Bits *)(p8 + 0x9f))->b4 && r11 == cnt) {
            AuctionSub_SetWindowText(0xac2b, 0);
            AuctionSub_WaitWindowText(obj);
            AuctionSub_WaitKeyOrTouch(obj);
            AuctionSub_SetWindowText(0xac2c, 0);
            AuctionSub_WaitWindowText(obj);
            AuctionSub_WaitKeyOrTouch(obj);
            if (!((Bits *)(p8 + 0xa1))->b6) {
                p8[0xa1] |= 0x40;
                AuctionSub_SetWindowText(0xac4e, 0);
                AuctionSub_WaitWindowText(obj);
                AuctionSub_WaitKeyOrTouch(obj);
                AuctionSub_SetWindowText(0xac4f, 0);
                AuctionSub_WaitWindowText(obj);
                AuctionSub_WaitKeyOrTouch(obj);
            }
        }
    }
    if (!((Bits *)(p8 + 0xa1))->b5) {
        p8[0xa1] |= 0x20;
        AuctionSub_SetWindowText(0xac4a, 0);
        AuctionSub_WaitWindowText(obj);
        AuctionSub_WaitKeyOrTouch(obj);
        AuctionSub_SetWindowText(0xac4b, 0);
        AuctionSub_WaitWindowText(obj);
        AuctionSub_WaitKeyOrTouch(obj);
    }
    AuctionSub_SetWindowText(0xac2d, 0);
    AuctionSub_WaitWindowText(obj);
    AuctionSub_WaitKeyOrTouch(obj);
    r4 = SaveData_GetByteVariable(0x16);
    switch (r4) {
    case 2: p8[0x9c] |= 2; break;
    case 5: p8[0x9c] |= 4; break;
    case 9: p8[0x9c] |= 8; break;
    case 10: p8[0x9c] |= 0x10; break;
    case 0x11: p8[0x9c] |= 0x20; break;
    }
    if (AuctionSub_GetCurrentAssignmentGroupFlagMaskOne()) {
        i = 0;
        goto c4;
        b4:
        gAuctionSub[0x3d4 + i] = 1;
        i++;
        c4:
        if (i < 5) goto b4;
        AuctionSub_RebuildDetailDisplay(*(s32 *)(gAuctionSub + 0x15c), 1, 0);
    }
    r5 = 0;
    switch (r4) {
    case 2:
        r4 = Auction_GetAssignmentGroupIndex(2);
        if (Auction_GetAssignmentGroupFlagMaskOne(r4) == 0 && Auction_GetAssignmentGroupFlagMaskTwo(r4) == 0) {
            if (Auction_GetAssignedBidder(2) == 0x20) { SaveData_SetFlag(0x6da, 1); r5 = 1; }
            if (Auction_GetAssignedBidder(1) == 0x20) { SaveData_SetFlag(0x6db, 1); r5 = 1; }
            if (Auction_GetAssignedBidder(3) == 0x20) r5 = 1;
            if (r5 != 0) SaveData_SetFlag(0x700, 1);
        } else if (x10 != 0) {
            SaveData_SetFlag(0x700, 1);
            SaveData_SetFlag(0x701, 1);
        }
        break;
    case 5:
        r4 = Auction_GetAssignmentGroupIndex(5);
        if (Auction_GetAssignmentGroupFlagMaskOne(r4) == 0 && Auction_GetAssignmentGroupFlagMaskTwo(r4) == 0) {
            if (Auction_GetAssignedBidder(5) == 0x20) r5 = 1;
            if (Auction_GetAssignedBidder(4) == 0x20) r5 = 1;
            if (Auction_GetAssignedBidder(6) == 0x20) { SaveData_SetFlag(0x6dd, 1); r5 = 1; }
            if (Auction_GetAssignedBidder(7) == 0x20) r5 = 1;
            if (r5 != 0) SaveData_SetFlag(0x702, 1);
        } else if (x10 != 0) {
            SaveData_SetFlag(0x702, 1);
            SaveData_SetFlag(0x703, 1);
        }
        break;
    case 9:
        r4 = Auction_GetAssignmentGroupIndex(9);
        if (Auction_GetAssignmentGroupFlagMaskOne(r4) == 0 && Auction_GetAssignmentGroupFlagMaskTwo(r4) == 0) {
            if (Auction_GetAssignedBidder(9) == 0x20) r5 = 1;
            if (Auction_GetAssignedBidder(8) == 0x20) { SaveData_SetFlag(0x6dc, 1); r5 = 1; }
            if (Auction_GetAssignedBidder(0xf) == 0x20) r5 = 1;
            if (Auction_GetAssignedBidder(0x10) == 0x20) r5 = 1;
            if (r5 != 0) SaveData_SetFlag(0x704, 1);
        } else if (x10 != 0) {
            SaveData_SetFlag(0x704, 1);
            SaveData_SetFlag(0x705, 1);
        }
        break;
    case 10:
        r4 = Auction_GetAssignmentGroupIndex(10);
        if (Auction_GetAssignmentGroupFlagMaskOne(r4) == 0 && Auction_GetAssignmentGroupFlagMaskTwo(r4) == 0) {
            if (Auction_GetAssignedBidder(10) == 0x20) r5 = 1;
            if (Auction_GetAssignedBidder(11) == 0x20) r5 = 1;
            if (Auction_GetAssignedBidder(14) == 0x20) r5 = 1;
            if (Auction_GetAssignedBidder(12) == 0x20) r5 = 1;
            if (r5 != 0) SaveData_SetFlag(0x706, 1);
        } else if (x10 != 0) {
            SaveData_SetFlag(0x706, 1);
            SaveData_SetFlag(0x707, 1);
        }
        break;
    case 0x11:
        r4 = Auction_GetAssignmentGroupIndex(0x11);
        if (Auction_GetAssignmentGroupFlagMaskOne(r4) == 0 && Auction_GetAssignmentGroupFlagMaskTwo(r4) == 0) {
            if (Auction_GetAssignedBidder(0x11) == 0x20) r5 = 1;
            if (Auction_GetAssignedBidder(0xd) == 0x20) r5 = 1;
            if (Auction_GetAssignedBidder(0x12) == 0x20) r5 = 1;
            if (Auction_GetAssignedBidder(0x13) == 0x20) { SaveData_SetFlag(0x6de, 1); r5 = 1; }
            if (r5 != 0) SaveData_SetFlag(0x708, 1);
        } else if (x10 != 0) {
            SaveData_SetFlag(0x708, 1);
            SaveData_SetFlag(0x709, 1);
        }
        break;
    }
    r5 = AuctionSub_CreateThreeChoiceWindow(a1);
    w4: if (Obj_GetStateById(r5) != 3) { obj->cb(1); goto w4; }
    return r5;
}
