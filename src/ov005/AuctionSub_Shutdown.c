#include "task.h"
#include "auction_sub_state.h"
#include "ui_texture_cache.h"
typedef struct { u8 pad[0xc]; void (*yieldCallback)(s32); } AuctionSubTaskView;
#include "save_data.h"
extern AuctionSubState *gAuctionSub;
extern u32 *gUiWindowSharedHelpLayoutResource;
extern void UiObj_RequestDestroy(void *object);
extern s32 UiObj_TestRegistryAbsence(void *);
extern SaveAuctionState *Auction_GetSavedState(void);
extern s32 AuctionSub_GetCurrentAssignmentGroupFlagMaskOne(void);
extern void UiTextPanel_ReleaseGroup(void);
extern void SubOam_ClearRange(s32, s32);
extern void MenuGraphics_QueueSubOam(void);
extern void AuctionSub_DestroyRecordedTextObjects(s32);
extern void MenuGraphics_ReleaseSprites(void *, s32);
extern void AuctionSub_ReleasePaletteAndCharacterResources(s32);
extern void AuctionSub_ReleaseBgTilemaps(s32);
extern void AuctionSub_ReleaseSubBg0Tilemap(s32);
extern void EventScript_ReleaseChoiceFaceTexture(void);
extern void UiTexture_Release(UiTextureCacheEntry *texture);
extern void MenuGraphics_ResetSubDisplay(void);
extern void MenuGraphics_SetSubScreenLayoutResetPending(s32);
extern void UiResource_FreeLoadedData(void *);
extern void Mem_Free(void *);

void AuctionSub_Shutdown(AuctionSubTaskView *task, s32 clearVram, s32 subDisplayResetMode)
{
    void *uiObject;
    if (gAuctionSub->availableBalanceWindow != 0) {
        UiObj_RequestDestroy(gAuctionSub->availableBalanceWindow);
        uiObject = gAuctionSub->availableBalanceWindow;
        w1:
        if (UiObj_TestRegistryAbsence(uiObject) == 0) {
            task->yieldCallback(1);
            goto w1;
        }
        gAuctionSub->availableBalanceWindow = 0;
    }
    if (gAuctionSub->chargeAmountWindow != 0) {
        UiObj_RequestDestroy(gAuctionSub->chargeAmountWindow);
        uiObject = gAuctionSub->chargeAmountWindow;
        w2:
        if (UiObj_TestRegistryAbsence(uiObject) == 0) {
            task->yieldCallback(1);
            goto w2;
        }
        gAuctionSub->chargeAmountWindow = 0;
    }
    Auction_GetSavedState();
    if (AuctionSub_GetCurrentAssignmentGroupFlagMaskOne() != 0 && gAuctionSub->itemPreviewWindow != 0) {
        UiObj_RequestDestroy(gAuctionSub->itemPreviewWindow);
        uiObject = gAuctionSub->itemPreviewWindow;
        w3:
        if (UiObj_TestRegistryAbsence(uiObject) == 0) {
            task->yieldCallback(1);
            goto w3;
        }
        gAuctionSub->itemPreviewWindow = 0;
    }
    UiTextPanel_ReleaseGroup();
    w4:
        if (UiObj_TestRegistryAbsence(0) == 0) {
            task->yieldCallback(1);
            goto w4;
        }
    Task_SetPostCallback((TaskRecord *)task, 0);
    SubOam_ClearRange(0, -1);
    MenuGraphics_QueueSubOam();
    if (clearVram == 1) AuctionSub_DestroyRecordedTextObjects(1);
    MenuGraphics_ReleaseSprites(&gAuctionSub->sprites, 1);
    AuctionSub_ReleasePaletteAndCharacterResources(clearVram);
    AuctionSub_ReleaseBgTilemaps(clearVram);
    AuctionSub_ReleaseSubBg0Tilemap(clearVram);
    EventScript_ReleaseChoiceFaceTexture();
    if (gAuctionSub->itemPreviewTexture != 0) UiTexture_Release((UiTextureCacheEntry *)gAuctionSub->itemPreviewTexture);
    if (subDisplayResetMode == 0) {
        MenuGraphics_ResetSubDisplay();
    } else if (subDisplayResetMode == 1) {
        MenuGraphics_SetSubScreenLayoutResetPending(1);
    }
    UiResource_FreeLoadedData(gAuctionSub->layoutResource);
    UiResource_FreeLoadedData(gUiWindowSharedHelpLayoutResource);
    {
        void *auctionSub = gAuctionSub;
        gUiWindowSharedHelpLayoutResource = 0;
        Mem_Free(auctionSub);
    }
    gAuctionSub = 0;
}
