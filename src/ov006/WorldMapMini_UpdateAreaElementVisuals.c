#include "ui_object.h"
#pragma opt_lifetimes off

typedef struct WorldMapMiniRuntimeStateView {
    u8 pad[0x50];
    u8 defaultPaletteBank;
    u8 selectedPaletteBank;
    u8 alternatePaletteBank;
    u8 selectedAlternatePaletteBank;
} WorldMapMiniRuntimeStateView;

typedef struct AreaElementColorSelectors {
    u8 colorIndices[5];
} AreaElementColorSelectors;

typedef struct {
    AreaElementColorSelectors selectors;
    u8 reserved[3];
    u32 unreferencedWords[2];
} WorldMapMiniAreaElementColorStorage;

typedef char WorldMapMiniAreaElementColorStorageSizeCheck
    [(sizeof(WorldMapMiniAreaElementColorStorage) == 16) ? 1 : -1];

#include "save_data.h"

extern WorldMapMiniRuntimeStateView *gWorldMapMiniRuntimeState;
extern s8 gAuctionSelectedAreaId;
extern const WorldMapMiniAreaElementColorStorage gWorldMapMiniAreaElementColorSelectors;
extern UiElement *UiElement_FindById(void *, u32);
extern UiElement *UiElement_GetFollowingElement(void *, s32);
extern s32 Auction_GetAssignmentGroupIndex(s32);
extern s32 Auction_GetAssignmentGroupFlagMaskOne(s32);
extern s32 Auction_GetAssignedBidder(s32);
extern void UiElement_SetColor(void *, u32);
extern void UiImage_SetPaletteBank(void *, u32);
extern u32 UiImage_GetDescriptorTextureRectIndex(void *);
extern void UiImage_SetTextureRectIndex(void *, u32);
extern SaveAuctionState *Auction_GetSavedState(void);
extern s32 WorldMap_IsAreaEntryEnabled(s32);
extern s32 Auction_TestMappedAssignmentGroupFlag(s32);

void WorldMapMini_UpdateAreaElementVisuals(s32 areaId, u8 *uiObject, u32 colorSelectorIndex)
{
    AreaElementColorSelectors colorSelectors = gWorldMapMiniAreaElementColorSelectors.selectors;
    //DECL
    UiElement *element;
    s32 assignedBidder;
    u32 paletteBank;
    SaveAuctionState *savedState;
    s32 followingIndex;
    s32 flagMaskOne;
    //ENDDECL
    if (areaId == 0) {
        return;
    }
    element = UiElement_FindById(&((UiObj *)uiObject)->elementStorage, 0);
    followingIndex = (s32)((u32)areaId - 1);
    element = UiElement_GetFollowingElement(element, followingIndex);
    flagMaskOne = Auction_GetAssignmentGroupFlagMaskOne(Auction_GetAssignmentGroupIndex(areaId));
    assignedBidder = Auction_GetAssignedBidder(areaId);
    if (assignedBidder == 0x20 || flagMaskOne != 0) {
        if (gAuctionSelectedAreaId == areaId) {
            paletteBank = gWorldMapMiniRuntimeState->selectedAlternatePaletteBank;
        } else {
            paletteBank = gWorldMapMiniRuntimeState->alternatePaletteBank;
        }
    } else {
        if (gAuctionSelectedAreaId == areaId) {
            paletteBank = gWorldMapMiniRuntimeState->selectedPaletteBank;
        } else {
            paletteBank = gWorldMapMiniRuntimeState->defaultPaletteBank;
        }
    }
    UiElement_SetColor(element, colorSelectors.colorIndices[colorSelectorIndex]);
    UiImage_SetPaletteBank(element, paletteBank);
    element = UiElement_GetFollowingElement(UiElement_FindById(&((UiObj *)uiObject)->elementStorage, 0x14), followingIndex);
    if (assignedBidder == 0x20 || flagMaskOne != 0) {
        element->flagsWord |= UI_ELEMENT_FLAG_VISIBLE;
        UiImage_SetTextureRectIndex(element, UiImage_GetDescriptorTextureRectIndex(element));
    }
    savedState = Auction_GetSavedState();
    if (WorldMap_IsAreaEntryEnabled(areaId) == 0) {
        return;
    }
    if ((u32)(savedState->flagBytes[0] << 31) >> 31 == 0) {
        return;
    }
    if (Auction_TestMappedAssignmentGroupFlag(areaId) != 0) {
        return;
    }
    element->flagsWord |= UI_ELEMENT_FLAG_VISIBLE;
    UiImage_SetTextureRectIndex(element, 0x39);
}

// linker-alias: gWorldMapMiniAreaElementColorSelectorsUnreferencedData gWorldMapMiniAreaElementColorSelectors 5 .rodata
const WorldMapMiniAreaElementColorStorage gWorldMapMiniAreaElementColorSelectors = {
    {{ 27, 28, 29, 30, 31 }},
    { 0, 0, 0 },
    { 2, 13 },
};
