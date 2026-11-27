#include "types.h"

typedef struct { u8 pad[0xc]; void (*cb)(s32); } O;
typedef struct { u8 b0 : 1; u8 b1 : 1; u8 b2 : 1; u8 b3 : 1; u8 b4 : 1; u8 b5 : 1; u8 b6 : 1; u8 b7 : 1; } Bits;

extern u8 *gAuctionSub;
extern s8 gAuctionOutcomeSequencePending;
extern s8 gAuctionSubInitialBranchEntered;
extern u8 *Auction_GetSavedState(void);
extern u16 *Scene_GetPreviousState(void);
extern void AuctionSub_Initialize(O *);
extern void AuctionSub_InitializeTypeValueRows(void);
extern void AuctionSub_ClearSpriteActiveFlags(void);
extern void AuctionSub_EnableSpriteDrawing(void);
extern void Task_SetPostCallback(void *, void *);
extern void AuctionSub_DrawSpriteEntries(void);
extern void AuctionSub_RebuildDetailDisplay(s32, s32, s32);
extern u8 *SaveData_GetUnitRosterBase(void);
extern void EventScript_SetOverlayLoadHandshakeState(s32);
extern s32 EventScript_IsQueueActive(void);
extern void Unit_ResolveSelector(s32);
extern s32 Unit_GetFaceTextureId(void);
extern void EventScript_EnsureChoiceFaceTexture(s32, s32);
extern s32 UiResource_AreLoadsComplete(void);
extern s32 AuctionSub_RunInitialChoiceSequence(O *, s32);
extern s32 AuctionSub_RunFollowupChoiceSequence(O *, s32);
extern s32 AuctionSub_RunActionChoiceList(O *);
extern void SaveData_GetByteVariable(s32);
extern void AuctionSub_BuildBidderList(void);
extern void Auction_RunScreenFade(O *, s32);
extern void AuctionSub_Shutdown(O *, s32, s32);
extern void AuctionSub_RunCounterAndFlagLists(O *);
extern void SaveData_SetFlag(s32, s32);

s32 AuctionSub_Main(O *obj)
{
    s32 st;
    u8 *p8 = Auction_GetSavedState();
    u16 *p4 = Scene_GetPreviousState();
    u8 *sv;

    AuctionSub_Initialize(obj);
    AuctionSub_InitializeTypeValueRows();
    AuctionSub_ClearSpriteActiveFlags();
    AuctionSub_EnableSpriteDrawing();
    Task_SetPostCallback(obj, AuctionSub_DrawSpriteEntries);
    *(s32 *)(gAuctionSub + 0x15c) = 0;
    AuctionSub_RebuildDetailDisplay(*(s32 *)(gAuctionSub + 0x15c), *p4 != 6, 0);
    st = 0;
    if (*p4 == 6) st = 1;
    sv = SaveData_GetUnitRosterBase();
    *(s32 *)(gAuctionSub + 0x158) = *(u16 *)(sv + 0x25e0);
    EventScript_SetOverlayLoadHandshakeState(2);
    w1: if (EventScript_IsQueueActive() != 0) { obj->cb(1); goto w1; }
    Unit_ResolveSelector(0x1b);
    EventScript_EnsureChoiceFaceTexture(Unit_GetFaceTextureId(), 1);
    w2: if (UiResource_AreLoadsComplete() == 0) { obj->cb(1); goto w2; }
    for (;;) {
        *(s32 *)(gAuctionSub + 0x158) = *(u16 *)(sv + 0x25e0);
        if (gAuctionSubInitialBranchEntered == 0 && gAuctionOutcomeSequencePending == 0) {
            gAuctionSubInitialBranchEntered = 1;
            st = AuctionSub_RunInitialChoiceSequence(obj, st);
        } else {
            st = AuctionSub_RunFollowupChoiceSequence(obj, st);
        }
        switch (st) {
        case 0:
            if (((Bits *)(p8 + 0x9f))->b3) {
                if (AuctionSub_RunActionChoiceList(obj) == 0) continue;
            }
            SaveData_GetByteVariable(0x16);
            AuctionSub_BuildBidderList();
            Auction_RunScreenFade(obj, 1);
            *(u16 *)(sv + 0x25e0) = *(s32 *)(gAuctionSub + 0x158);
            AuctionSub_Shutdown(obj, 1, 0);
            return 2;
        case 2:
            AuctionSub_RunCounterAndFlagLists(obj);
            break;
        case 1:
            Auction_RunScreenFade(obj, 0x21);
            AuctionSub_Shutdown(obj, 0, 2);
            SaveData_SetFlag(0x711, 1);
            return 3;
        case 4:
            gAuctionOutcomeSequencePending = 0;
            gAuctionSubInitialBranchEntered = 0;
            AuctionSub_Shutdown(obj, 0, 1);
            return 1;
        }
    }
}
