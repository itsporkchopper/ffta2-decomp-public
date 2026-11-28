#include "types.h"

typedef struct ClanPubStateAccess {
    u8 pad0[0x7c];
    u8 state;
    u8 f7d;
    u8 eventKind;
    u8 delayCounter;
    u16 entryId;
    u8 entryCount;
    u8 selectedEntryIndex;
    u8 adjustedRosterCount;
    u8 pad85[0x8c - 0x85];
    u16 entryIds[10];
    u8 pada0[0xa8 - 0xa0];
    s32 b0 : 1;
    s32 b1 : 1;
    s32 b2 : 1;
    s32 b3 : 1;
    s32 b4 : 1;
    s32 b5 : 1;
    s32 b6 : 1;
    s32 refreshWorkingEntryPending : 1;
    s32 padaa : 24;
    u8 fac[0x8];
    u8 fb4[0x2c0 - 0xb4];
    u32 entryHeader;
    u32 compositeMenu;
    u32 contentLists;
    u32 f2cc;
    u32 messageRequest;
} ClanPubStateAccess;

typedef struct ClanPubMessageRequestStorage {
    u32 sizeMode;
    u32 verticalAnchorMode;
    u32 transitionMode;
    u32 frameStyle;
    s16 xPlacementOperand;
    s16 yPlacementOperand;
    u32 w14;
    u32 titleSelector;
    u32 revealDelayMode;
    s32 b0 : 1;
    s32 b1 : 1;
    s32 b2 : 1;
    s32 b3 : 1;
    s32 pad20 : 28;
    u16 messageId;
    u16 pad26;
    ClanPubStateAccess *host;
    u16 advanceButtonMask;
    u16 pad2e;
    s32 choiceCallbacksEnabled : 1;
    s32 pad30 : 31;
} ClanPubMessageRequestStorage;

typedef struct ClanPubCompositeMenuCreateFlags { s32 hitRegionEnabled : 1; s32 contentPanelOnly : 1; s32 pad : 30; } ClanPubCompositeMenuCreateFlags;

extern u8 gClanPubEntryEvaluationScaleOverrideTableStorage[];
extern u32 gTextSubstitutionToken37Value;

extern void MI_CpuFill8(void *destination, u32 fillValue, u32 byteCount);
extern void MI_CpuCopy8(void *source, void *destination, u32 byteCount);
extern u32 MenuWidget_GetEntryDisplayVariant(u32 entryId);
extern u32 MenuWidget_CreateCompositeMenu(u32 menuKind, u32 contentId, void *inputFlags, u32 d);
extern u32 ClanPub_GetAdjustedRosterCount(ClanPubStateAccess *clanPubWindow, s32 entryIndex);
extern void MenuWidget_Destroy(u32 widget);
extern void ClanPub_SetEntrySlots(ClanPubStateAccess *clanPubWindow, s32 entryIndex, void *slotValues, s32 requestedSlotCount, s32 updateEvaluation);
extern u32 ClanPub_FindEntryIndexWithoutLeadSlotWithStateExclusions(ClanPubStateAccess *clanPubWindow);
extern void ClanPub_UpdateSelectedEntryUnitStripFlags(ClanPubStateAccess *clanPubWindow);
extern u32 ClanPub_CreatePresetContentLists(u32 entryId, u32 selectedEntryIndex);
extern void Sound_PlayMenuEffect(u32 soundEffectId);
extern u32 MenuWidget_GetEntryInitialDayCountdown(u32 entryId);
extern BOOL ClanPub_AreEntryLeadSlotsPopulatedWithStateExclusions(ClanPubStateAccess *clanPubWindow);
extern BOOL MenuWidget_IsEntryInStatesFiveSixEightTenToTwelveOrFourteen(u32 entryId);
extern u32 UiWindow_CreateMessageRequest(ClanPubMessageRequestStorage *requestParameters);
extern void UiWindow_OpenRequest(void);
extern void MenuWidget_CloseTree(u32 widget);
extern void ClanPub_UpdateUnitStripScrollingEnabled(ClanPubStateAccess *clanPubWindow, u32 enabled);
extern void ClanPub_PrepareSelectedEntryResourceLoads(ClanPubStateAccess *clanPubWindow);
extern u32 ClanPub_GetResource(void);
extern u8 *ClanPub_GetSelectedEntry(ClanPubStateAccess *clanPubWindow);
extern u32 ClanPub_CreateEntryHeader(u32 messageOffset, u32 entryIndex, u32 entryCount, u32 layoutResource);
extern void ClanPub_SuspendMapCursor(void);
extern void MenuWidget_SetInteractionEnabled(u32 widget, u32 enabled);
extern void Graphics_RequestScreenFade(u32 fadeMode, u32 screenSelection, u32 duration, u32 d);

u32 ClanPub_SetState(ClanPubStateAccess *window, u32 state)
{
    ClanPubMessageRequestStorage requestStorage;
    ClanPubCompositeMenuCreateFlags compositeFlags;
    u8 displayVariantModes[6];
    u32 r4;
    u32 layoutResource;
    u8 *selectedEntry;
    if (window == 0) {
        return 0;
    }
    switch (state) {
    case 2:
        displayVariantModes[0] = gClanPubEntryEvaluationScaleOverrideTableStorage[0xb4];
        displayVariantModes[1] = gClanPubEntryEvaluationScaleOverrideTableStorage[0xb5];
        displayVariantModes[2] = gClanPubEntryEvaluationScaleOverrideTableStorage[0xb6];
        displayVariantModes[3] = gClanPubEntryEvaluationScaleOverrideTableStorage[0xb7];
        displayVariantModes[4] = gClanPubEntryEvaluationScaleOverrideTableStorage[0xb8];
        displayVariantModes[5] = gClanPubEntryEvaluationScaleOverrideTableStorage[0xb9];
        MI_CpuFill8(&compositeFlags, 0, 4);
        compositeFlags.contentPanelOnly = 1;
        r4 = MenuWidget_GetEntryDisplayVariant(window->entryId);
        window->compositeMenu = MenuWidget_CreateCompositeMenu(displayVariantModes[r4], window->entryId, &compositeFlags, 0);
        window->adjustedRosterCount = ClanPub_GetAdjustedRosterCount(window, -1);
        if (window->adjustedRosterCount == 0) {
            window->b5 = 1;
        }
        break;
    case 4:
        if (window->contentLists != 0) {
            MenuWidget_Destroy(window->contentLists);
        }
        ClanPub_SetEntrySlots(window, window->selectedEntryIndex, window->fb4, 6, 1);
        r4 = ClanPub_FindEntryIndexWithoutLeadSlotWithStateExclusions(window);
        if (r4 == 0xff) {
            window->selectedEntryIndex = window->entryCount;
        } else {
            window->selectedEntryIndex = r4;
        }
        ClanPub_UpdateSelectedEntryUnitStripFlags(window);
        window->contentLists = ClanPub_CreatePresetContentLists(window->entryId, r4);
        window->b4 = 0;
        Sound_PlayMenuEffect(0xc);
        break;
    case 6:
        r4 = 0;
        MI_CpuFill8(&requestStorage, 0, 0x34);
        MI_CpuFill8(&requestStorage, 0, 0x24);
        requestStorage.revealDelayMode = 1;
        requestStorage.b3 = 1;
        requestStorage.frameStyle = 0;
        requestStorage.titleSelector = 0;
        requestStorage.revealDelayMode = 1;
        requestStorage.xPlacementOperand = 0x7fff;
        requestStorage.yPlacementOperand = 0x7fff;
        requestStorage.verticalAnchorMode = 0;
        requestStorage.transitionMode = 1;
        requestStorage.sizeMode = 1;
        requestStorage.host = window;
        requestStorage.b0 = 1;
        switch (window->eventKind) {
        case 1:
            if (window->b6 != 0) {
                requestStorage.messageId = 0xafff;
                gTextSubstitutionToken37Value = MenuWidget_GetEntryInitialDayCountdown(window->entryId);
            } else if (ClanPub_AreEntryLeadSlotsPopulatedWithStateExclusions(window) == 0) {
                requestStorage.messageId = 0xb002;
            } else {
                requestStorage.choiceCallbacksEnabled = 1;
                requestStorage.messageId = 0xb006;
            }
            break;
        case 2:
            requestStorage.choiceCallbacksEnabled = 1;
            requestStorage.messageId = 0xb000;
            break;
        case 7:
            if (MenuWidget_IsEntryInStatesFiveSixEightTenToTwelveOrFourteen(window->entryIds[window->selectedEntryIndex]) != 0) {
                requestStorage.messageId = 0xb060;
            } else {
                requestStorage.messageId = 0xb003;
            }
            r4 = 1;
            break;
        }
        if (requestStorage.choiceCallbacksEnabled == 0) {
            requestStorage.advanceButtonMask = 3;
        }
        window->messageRequest = UiWindow_CreateMessageRequest(&requestStorage);
        UiWindow_OpenRequest();
        if (r4 == 0) {
            Sound_PlayMenuEffect(1);
        }
        break;
    case 8:
        MenuWidget_CloseTree(window->contentLists);
        ClanPub_UpdateUnitStripScrollingEnabled(window, 0);
        break;
    case 10:
        ClanPub_PrepareSelectedEntryResourceLoads(window);
        layoutResource = ClanPub_GetResource();
        selectedEntry = ClanPub_GetSelectedEntry(window);
        if (window->refreshWorkingEntryPending == 0) {
            MI_CpuCopy8(selectedEntry, window->fac, 0x20);
        }
        window->entryHeader = ClanPub_CreateEntryHeader(selectedEntry[2], window->selectedEntryIndex, window->entryCount, layoutResource);
        window->b4 = 1;
        Sound_PlayMenuEffect(0xc);
        break;
    case 11:
        ClanPub_SuspendMapCursor();
        if (window->entryHeader != 0) {
            MenuWidget_CloseTree(window->entryHeader);
            Sound_PlayMenuEffect(5);
        }
        break;
    case 12:
        switch (window->f7d) {
        case 1:
            MenuWidget_SetInteractionEnabled(window->contentLists, 0);
            window->delayCounter = 8;
            break;
        case 2:
            window->delayCounter = 8;
            break;
        case 3:
            MenuWidget_SetInteractionEnabled(window->contentLists, 0);
            window->delayCounter = 8;
            break;
        }
        break;
    case 15:
        if (window->entryHeader != 0) {
            MenuWidget_CloseTree(window->entryHeader);
        }
        if (window->contentLists != 0) {
            MenuWidget_CloseTree(window->contentLists);
        }
        ClanPub_UpdateUnitStripScrollingEnabled(window, 0);
        if (window->compositeMenu != 0) {
            MenuWidget_CloseTree(window->compositeMenu);
            Sound_PlayMenuEffect(5);
        }
        Graphics_RequestScreenFade(1, 3, 0x10, 0);
        break;
    }
    window->state = state;
    return 1;
}
