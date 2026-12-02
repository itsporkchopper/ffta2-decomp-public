#include "auction_sub_window_presets.h"
#include "auction_sub_state.h"
#include "ui_object.h"

#include "save_data.h"

extern AuctionSubState *gAuctionSub;

extern SaveAuctionState *Auction_GetSavedState(void);
extern UiLayoutHeader *UiElements_BuildFromLayout(void *, u32, u32, void *);
extern void *UiElement_FindById(void *, u32);
extern void UiText_SetMessage(void *, u16, u32);
extern void UiObj_SetRect(void *, s32, s32, u32, u32);
extern void UiObj_ConfigureTransitions(void *, void *);
extern void UiObj_ShowTree(void *);
extern void UiImage_SetTexture(void *, u32);
extern void UiImage_QueueTextureUpload(void *, u32, void *, u32);
extern void UiImage_SetPaletteIndex(void *, u32);
extern s32 Stub_ReturnZero(void *, u32);

s32 AuctionSub_HandleItemPreviewMessage(UiObj *object, s32 *msg)
{
    UiTransitionPreset transitions;
    UiLayoutHeader *layoutHeader;
    SaveAuctionState *savedState;
    void *w;
    u32 messageId;

    savedState = Auction_GetSavedState();
    if (msg[0] == 1) {
        u32 layoutResource = gAuctionSub->layoutResource;
        if (object != 0) {
            layoutHeader = UiElements_BuildFromLayout(&object->elementStorage, layoutResource, 0xa, object);
        } else {
            layoutHeader = 0;
        }
        messageId = savedState->groupRewardItemIds[gAuctionSub->assignmentGroupIndex] + 0x2af8;
        w = UiElement_FindById(&object->elementStorage, 5);
        UiText_SetMessage(w, messageId, 0);
        UiObj_SetRect(object, layoutHeader->originX, layoutHeader->originY, layoutHeader->width, layoutHeader->height);
        transitions = gAuctionSubItemPreviewTransitionStorage;
        UiObj_ConfigureTransitions(object, &transitions);
        UiObj_ShowTree(object);
        w = UiElement_FindById(&object->elementStorage, 2);
        UiImage_SetTexture(w, gAuctionSub->itemPreviewTexture);
        UiImage_QueueTextureUpload(w, 0, gAuctionSub->itemIconPixels, 0x80);
        UiImage_SetPaletteIndex(w, gAuctionSub->itemIconPaletteIndex);
    } else {
        return Stub_ReturnZero(object, 0);
    }
    return 0;
}
