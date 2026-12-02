#include "world_map_state.h"
#include "save_data.h"
extern WorldMapState *gWorldMap;
extern SaveAuctionState *Auction_GetSavedState(void);
extern s32 SaveData_GetByteVariable(s32 x);
extern s32 SaveData_GetCalendarMonth(void);
extern void SaveData_SetByteVariable(s32 a, s32 value);
extern s32 EventScript_GetWorldMapShipLineTravelMode(void);
extern void MenuWidget_ProcessDeferredEntryStateUpdates(void);
extern void WorldMap_PlaySound(s32 x);
extern void WorldMap_SetMenuButtonVisible(s32 x);
extern void WorldMap_DestroyNodeLabel(s32 x);
extern void WorldMap_SetAreaInfoPanelVisible(s32 x);
extern void WorldMap_SetNodeInfoPanelVisible(s32 x);
extern void WorldMap_DestroyAreaLabel(void);
extern void WorldMap_ResetAuctionPhaseFlags(void);
extern void WorldMap_ResetAuctions(void);
extern void WorldMap_ShowMessageWaitInput(s32 taskContext, s32 messageId, s32 yPlacementOperand);
extern void WorldMap_CreateCursorAreaLabel(void);
extern void WorldMap_AssignAuctionBidders(void);

#define S gWorldMap
#define OBJ50 (S->cursorEffectSlot->playbackAndDrawingEnabled)

void WorldMap_UpdateAuctionState(s32 taskContext) {
    SaveAuctionState *savedState = Auction_GetSavedState();
    s32 storedMonth;
    if (SaveData_GetByteVariable(0xc3) == 0) return;
    if (((u32)(savedState->flagBytes[0] << 31) >> 31) == 0) {
        storedMonth = SaveData_GetByteVariable(0xc3);
        if (storedMonth != SaveData_GetCalendarMonth()) return;
        WorldMap_PlaySound(0x8006);
        OBJ50 = 0;
        WorldMap_SetMenuButtonVisible(0);
        WorldMap_DestroyNodeLabel(0);
        if (S->areaPanelVisibilityRequest != 0) WorldMap_SetAreaInfoPanelVisible(0);
        if (S->nodePanelVisibilityRequest != 0) {
            S->nodePanelShown = 0;
            WorldMap_SetNodeInfoPanelVisible(0);
        }
        WorldMap_DestroyAreaLabel();
        WorldMap_ResetAuctionPhaseFlags();
        WorldMap_ResetAuctions();
        savedState->flagBytes[0] = (savedState->flagBytes[0] & ~1) | 1;
        savedState->flagBytes[5] = (savedState->flagBytes[5] & ~8) | 8;
        WorldMap_ShowMessageWaitInput(taskContext, 0xabe1, 0x4a);
        if (EventScript_GetWorldMapShipLineTravelMode() == 0) {
            WorldMap_SetMenuButtonVisible(1);
            OBJ50 = 1;
        }
        if (S->areaPanelVisibilityRequest != 0) {
            WorldMap_CreateCursorAreaLabel();
            WorldMap_SetAreaInfoPanelVisible(1);
        }
        if (S->nodePanelVisibilityRequest != 0) WorldMap_SetNodeInfoPanelVisible(1);
        S->cachedInfoNodeIndex = -1;
    } else {
        storedMonth = SaveData_GetByteVariable(0xc3);
        if (storedMonth == SaveData_GetCalendarMonth()) return;
        WorldMap_PlaySound(0x8006);
        OBJ50 = 0;
        WorldMap_SetMenuButtonVisible(0);
        WorldMap_DestroyNodeLabel(0);
        if (S->areaPanelVisibilityRequest != 0) WorldMap_SetAreaInfoPanelVisible(0);
        if (S->nodePanelVisibilityRequest != 0) {
            S->nodePanelShown = 0;
            WorldMap_SetNodeInfoPanelVisible(0);
        }
        WorldMap_DestroyAreaLabel();
        savedState->flagBytes[0] &= ~1;
        savedState->flagBytes[5] &= ~8;
        SaveData_SetByteVariable(0x1b3, 1);
        WorldMap_AssignAuctionBidders();
        WorldMap_ShowMessageWaitInput(taskContext, 0xabe2, 0x4a);
        if (EventScript_GetWorldMapShipLineTravelMode() == 0) {
            OBJ50 = 1;
            WorldMap_SetMenuButtonVisible(1);
        }
        if (S->areaPanelVisibilityRequest != 0) {
            WorldMap_CreateCursorAreaLabel();
            WorldMap_SetAreaInfoPanelVisible(1);
        }
        if (S->nodePanelVisibilityRequest != 0) WorldMap_SetNodeInfoPanelVisible(1);
        S->cachedInfoNodeIndex = -1;
        MenuWidget_ProcessDeferredEntryStateUpdates();
    }
}
