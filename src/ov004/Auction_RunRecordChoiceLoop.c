#include "types.h"

typedef struct { u32 a; u32 b; u8 *p; } G;
extern G gAuction;
typedef struct { u32 pad[3]; void (*fn)(int); } O;

extern s8 gAuctionSelectedAreaId;
extern u16 gTextSubstitutionToken15MessageId;
extern int gAuctionTextToken27Value;
extern int gAuctionTextToken28Value;

extern int UiObj_Create(int, int, void *, int);
extern void Pad_ClearPressed(void);
extern void Touch_ClearFlags(void);
extern void Auction_InitializeBidderSlots(void);
extern void Auction_WriteBidderSlotTilemap(void);
extern void func_ov004_02133fb8(int);
extern void Auction_ReplaceRecordOrItemTextObject(int);
extern void Auction_WriteOrdinalAndCountGlyphs(int, int);
extern void Auction_WriteSelectionStateGlyph(void);
extern void Auction_QueueMainTilemaps(void);
extern void Auction_SetPresentBidderFlags(void);
extern void Auction_RunScreenFade(O *, int);
extern u8 *Auction_GetSavedState(void);
extern u32 SaveData_GetByteVariable(u32);
extern u32 Auction_GetAssignmentGroupIndex(u32);
extern int Auction_GetAssignmentGroupFlagMaskOne(int);
extern void Text_SetPrimaryArgument(int);
extern void Text_SetSecondaryArgument(int);
extern int Auction_LoadItemIconAndGetBankIndex(O *, int);
extern int Auction_ShowChoiceMessageWithDescription(O *, int, int);
extern void Auction_ReleaseItemIcon(int);
extern int Auction_ShowChoiceMessage(O *, int, int);
extern void UiObj_SetVisible(int, int);
extern void Auction_ResetBidderSlotSelections(void);
extern void Auction_RunBidderSequenceWithSpriteContexts(O *, int, int);
extern void Auction_ResetAllBidderCountTransferStates(void);
extern void UiObj_RequestDestroy(int);
extern int UiObj_TestRegistryAbsence(int);
extern void Auction_DestroyListedUiObjects(void);
extern void Auction_LoadRecordProgressThresholds(int);
extern void func_ov004_021381f0(void);
extern void Auction_HandleAreaAssignmentDisplayMessage(void);
extern void func_ov004_0213864c(void);

#pragma opt_lifetimes off
int Auction_RunRecordChoiceLoop(O *o)
{
    int h0, h1, h2;
    int r10, r4, hh;
    u8 *q;
    u8 *r5;
    int v;

    *(s32 *)(gAuction.p + 0x9ec) = 0;
    q = gAuction.p;
    v = *(s8 *)(q + *(s8 *)(q + 0x972) + 0xd8c);
    gAuctionSelectedAreaId = v;
    *(s32 *)(q + 0x60) = 0;
    h0 = UiObj_Create(0, 0x7c, func_ov004_021381f0, 0);
    h1 = UiObj_Create(0, 0x7c, Auction_HandleAreaAssignmentDisplayMessage, 0);
    h2 = UiObj_Create(0, 0x7c, func_ov004_0213864c, 0);
    Pad_ClearPressed();
    Touch_ClearFlags();
    Auction_InitializeBidderSlots();
    gAuction.p[0x971] = 1;
    for (;;) {
        if (*(s8 *)(gAuction.p + 0x970) != 0) break;
        o->fn(1);
    }
    Auction_WriteBidderSlotTilemap();
    func_ov004_02133fb8(1);
    Auction_ReplaceRecordOrItemTextObject(gAuctionSelectedAreaId);
    Auction_WriteOrdinalAndCountGlyphs(*(s8 *)(gAuction.p + 0x972), *(s8 *)(gAuction.p + 0x973));
    Auction_WriteSelectionStateGlyph();
    Auction_QueueMainTilemaps();
    Auction_SetPresentBidderFlags();
    o->fn(4);
    Auction_RunScreenFade(o, 0);
    r5 = Auction_GetSavedState();
    for (;;) {
        q = gAuction.p;
        v = ((s8 *)(q + 0xd8c))[*(s8 *)(q + 0x972)];
        ((s8 *)(q + 0xd8c))[*(s8 *)(q + 0x972)] = 0;
        gAuctionSelectedAreaId = v;
        gTextSubstitutionToken15MessageId = v + 0xfa0;
        if (v == 0) {
            r10 = 1;
            break;
        }
        for (;;) {
            r10 = Auction_GetAssignmentGroupIndex(SaveData_GetByteVariable(0x16));
            q = gAuction.p;
            gAuctionTextToken27Value = *(s8 *)(q + 0x972) + 1;
            gAuctionTextToken28Value = *(s8 *)(q + 0x973);
            gTextSubstitutionToken15MessageId = gAuctionSelectedAreaId + 0xfa0;
            hh = *(u16 *)(r5 + gAuctionSelectedAreaId * 2 + 0x2c);
            Text_SetPrimaryArgument(hh);
            Text_SetSecondaryArgument(1);
            r4 = Auction_LoadItemIconAndGetBankIndex(o, hh);
            { int t2 = r10; r10 = 0xac22; if (Auction_GetAssignmentGroupFlagMaskOne(t2) != 0) r10 = 0xac23; }
            r10 = Auction_ShowChoiceMessageWithDescription(o, r10, 0x10);
            Auction_ReleaseItemIcon(r4);
            if (r10 == 0) goto done;
            if (Auction_ShowChoiceMessage(o, 0xac20, 0x20) == 0) break;
        }
        Auction_RunScreenFade(o, 1);
        UiObj_SetVisible(h0, 0);
        UiObj_SetVisible(h1, 0);
        UiObj_SetVisible(h2, 0);
        *(s32 *)(gAuction.p + 0x9f0) = 1;
        Auction_ResetBidderSlotSelections();
        Auction_RunBidderSequenceWithSpriteContexts(o, 0xac21, 0);
        *(s32 *)(gAuction.p + 0x9f0) = 0;
        UiObj_SetVisible(h0, 1);
        UiObj_SetVisible(h1, 1);
        UiObj_SetVisible(h2, 1);
        Auction_ResetAllBidderCountTransferStates();
        *(s32 *)(gAuction.p + 0x60) = 0;
        q = gAuction.p;
        *(s8 *)(q + 0x972) = *(s8 *)(q + 0x972) + 1;
        q = gAuction.p;
        v = *(s8 *)(q + 0x972);
        v = ((s8 *)((s32)q + 0xd8c))[v];
        if (v != 0) {
            gAuctionSelectedAreaId = v;
            gAuction.p[0x8d9c] = 1;
            Auction_ReplaceRecordOrItemTextObject(gAuctionSelectedAreaId);
            Auction_WriteOrdinalAndCountGlyphs(*(s8 *)(gAuction.p + 0x972), *(s8 *)(gAuction.p + 0x973));
            Auction_WriteSelectionStateGlyph();
            Auction_QueueMainTilemaps();
            o->fn(4);
            Auction_RunScreenFade(o, 0);
        }
    }
done:
    Auction_RunScreenFade(o, 1);
    *(vu16 *)0x04000304 |= 0x8000;
    UiObj_RequestDestroy(h0);
    UiObj_RequestDestroy(h1);
    UiObj_RequestDestroy(h2);
    for (;;) {
        if (UiObj_TestRegistryAbsence(h0) != 0) break;
        o->fn(1);
    }
    for (;;) {
        if (UiObj_TestRegistryAbsence(h1) != 0) break;
        o->fn(1);
    }
    for (;;) {
        if (UiObj_TestRegistryAbsence(h2) != 0) break;
        o->fn(1);
    }
    Auction_DestroyListedUiObjects();
    Auction_LoadRecordProgressThresholds(gAuctionSelectedAreaId);
    gAuction.p[0x96c] = 0;
    gAuction.p[0x96d] = 0;
    gAuction.p[0x96e] = 0;
    Auction_ResetBidderSlotSelections();
    return r10;
}
