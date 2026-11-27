#include "types.h"

typedef struct { u8 pad[0xc]; void (*cb)(s32); } C;

extern u8 *gAuctionSub;
extern u32 *gUiWindowSharedHelpLayoutResource;
extern void UiObj_RequestDestroy(void);
extern s32 UiObj_TestRegistryAbsence(void *);
extern u8 *Auction_GetSavedState(void);
extern s32 AuctionSub_GetCurrentAssignmentGroupFlagMaskOne(void);
extern void UiTextPanel_ReleaseGroup(void);
extern void Task_SetPostCallback(void *, s32);
extern void SubOam_ClearRange(s32, s32);
extern void MenuGraphics_QueueSubOam(void);
extern void AuctionSub_DestroyRecordedTextObjects(s32);
extern void MenuGraphics_ReleaseSprites(void *, s32);
extern void AuctionSub_ReleasePaletteAndCharacterResources(s32);
extern void AuctionSub_ReleaseBgTilemaps(s32);
extern void AuctionSub_ReleaseSubBg0Tilemap(s32);
extern void EventScript_ReleaseChoiceFaceTexture(void);
extern void UiTexture_Release(void);
extern void MenuGraphics_ResetSubDisplay(void);
extern void MenuGraphics_SetSubScreenLayoutResetPending(s32);
extern void UiResource_FreeLoadedData(void *);
extern void Mem_Free(void *);

void AuctionSub_Shutdown(C *c, s32 a, s32 b)
{
    void *h;
    if (*(void **)(gAuctionSub + 0x44) != 0) {
        UiObj_RequestDestroy();
        h = *(void **)(gAuctionSub + 0x44);
        w1:
        if (UiObj_TestRegistryAbsence(h) == 0) {
            c->cb(1);
            goto w1;
        }
        *(void **)(gAuctionSub + 0x44) = 0;
    }
    if (*(void **)(gAuctionSub + 0x3c) != 0) {
        UiObj_RequestDestroy();
        h = *(void **)(gAuctionSub + 0x3c);
        w2:
        if (UiObj_TestRegistryAbsence(h) == 0) {
            c->cb(1);
            goto w2;
        }
        *(void **)(gAuctionSub + 0x3c) = 0;
    }
    Auction_GetSavedState();
    if (AuctionSub_GetCurrentAssignmentGroupFlagMaskOne() != 0 && *(void **)(gAuctionSub + 0x40) != 0) {
        UiObj_RequestDestroy();
        h = *(void **)(gAuctionSub + 0x40);
        w3:
        if (UiObj_TestRegistryAbsence(h) == 0) {
            c->cb(1);
            goto w3;
        }
        *(void **)(gAuctionSub + 0x40) = 0;
    }
    UiTextPanel_ReleaseGroup();
    w4:
        if (UiObj_TestRegistryAbsence(0) == 0) {
            c->cb(1);
            goto w4;
        }
    Task_SetPostCallback(c, 0);
    SubOam_ClearRange(0, -1);
    MenuGraphics_QueueSubOam();
    if (a == 1) AuctionSub_DestroyRecordedTextObjects(1);
    MenuGraphics_ReleaseSprites(gAuctionSub + 0x160, 1);
    AuctionSub_ReleasePaletteAndCharacterResources(a);
    AuctionSub_ReleaseBgTilemaps(a);
    AuctionSub_ReleaseSubBg0Tilemap(a);
    EventScript_ReleaseChoiceFaceTexture();
    if (*(s32 *)(gAuctionSub + 0x3fc) != 0) UiTexture_Release();
    if (b == 0) {
        MenuGraphics_ResetSubDisplay();
    } else if (b == 1) {
        MenuGraphics_SetSubScreenLayoutResetPending(1);
    }
    UiResource_FreeLoadedData(*(void **)(gAuctionSub + 0x38));
    UiResource_FreeLoadedData(gUiWindowSharedHelpLayoutResource);
    {
        void *p = gAuctionSub;
        gUiWindowSharedHelpLayoutResource = 0;
        Mem_Free(p);
    }
    gAuctionSub = 0;
}
