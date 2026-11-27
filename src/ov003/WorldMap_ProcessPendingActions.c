#include "types.h"

typedef struct WorldMapAuctionPhaseAccess { u8 pad[0x9c]; u8 auctionPhaseBit : 1; } WorldMapAuctionPhaseAccess;
typedef struct WorldMapPendingActionAccess { u8 pad0[0x8391]; s8 b8391; s8 b8392; s8 b8393; } WorldMapPendingActionAccess;
extern WorldMapPendingActionAccess *gWorldMap;
extern WorldMapAuctionPhaseAccess *Auction_GetSavedState(void);
extern u32 UiWindow_PreparePendingEntryResultFlags(void);
extern void WorldMap_FadeOutAndUnloadMusic(u32 *a, u32 b);
extern void WorldMap_LoadAndStartMusic(u32 *a, u32 b);
extern void WorldMap_SetMenuButtonVisible(u32 a);
extern void WorldMap_DestroyNodeLabel(u32 a);
extern void WorldMap_SetNodeInfoPanelVisible(u32 a);
extern void WorldMap_SetAreaInfoPanelVisible(u32 a);
extern void WorldMap_DestroyAreaLabel(void);
extern s32 UiWindow_RunEntryResultSequenceAndWait(u32 *a);
extern u32 SaveData_GetByteVariable(u32 a);
extern u32 SaveData_GetCalendarMonth(void);
extern void WorldMap_UpdateCursorAreaInfo(void);
extern void SaveData_SetFlag(u32 a, u32 b);
extern s32 EventScript_ProcessSceneActionWithStatusChecks(s32 a);
extern s32 EventScript_GetSceneActionMode(void);
extern void EventScript_RequestQueueStart(void);
extern s32 EventScript_IsQueueActive(void);
extern void WorldMap_RunScreenFade(u32 *a, u32 b);
extern void WorldMap_ExitAndRequestScene(u32 *a, u32 b);
extern void WorldMap_PlayFlaggedMusicAndEffect(u32 *a);
extern s32 UiWindow_PreparePendingEntryResults(void);

u32 WorldMap_ProcessPendingActions(u32 *context, s32 querySelector, s32 queryResult)
{
    u32 ret = 0;
    s8 savedUpdateState = gWorldMap->b8391;
    WorldMapAuctionPhaseAccess *auctionSave;
    u32 pendingUiFlags;
    s32 sceneSelector;
    u32 musicFlag;
    auctionSave = Auction_GetSavedState();
    pendingUiFlags = UiWindow_PreparePendingEntryResultFlags();
    if (pendingUiFlags != 0) {
        musicFlag = pendingUiFlags & 1;
        if (musicFlag != 0) WorldMap_FadeOutAndUnloadMusic(context, 0x1e);
        WorldMap_SetMenuButtonVisible(0);
        WorldMap_DestroyNodeLabel(1);
        gWorldMap->b8392 = 0;
        gWorldMap->b8391 = 0;
        WorldMap_SetNodeInfoPanelVisible(0);
        if (gWorldMap->b8393 != 0) {
            WorldMap_SetAreaInfoPanelVisible(0);
            WorldMap_DestroyAreaLabel();
        }
        WorldMap_SetMenuButtonVisible(0);
        if (UiWindow_RunEntryResultSequenceAndWait(context) == 1) {
            if (musicFlag != 0) WorldMap_LoadAndStartMusic(context, 0x26);
            WorldMap_SetMenuButtonVisible(1);
            gWorldMap->b8391 = savedUpdateState;
            if (savedUpdateState != 0) WorldMap_SetNodeInfoPanelVisible(1);
            WorldMap_SetMenuButtonVisible(1);
            if (auctionSave->auctionPhaseBit == 0) {
                if (SaveData_GetByteVariable(0xc3) == SaveData_GetCalendarMonth()) WorldMap_SetMenuButtonVisible(0);
            } else {
                if (SaveData_GetByteVariable(0xc3) != SaveData_GetCalendarMonth()) WorldMap_SetMenuButtonVisible(0);
            }
            if (gWorldMap->b8393 != 0) WorldMap_UpdateCursorAreaInfo();
        }
    }
    if (querySelector != 0xc) {
        SaveData_SetFlag(0x2c, 0);
        queryResult = EventScript_ProcessSceneActionWithStatusChecks(querySelector);
    }
    if (queryResult > 0) {
        WorldMap_DestroyNodeLabel(1);
        gWorldMap->b8392 = 0;
        gWorldMap->b8391 = 0;
        WorldMap_SetNodeInfoPanelVisible(0);
        WorldMap_SetMenuButtonVisible(0);
        sceneSelector = EventScript_GetSceneActionMode();
        if (sceneSelector == 4) goto four;
        if (sceneSelector != 9) goto other;
        EventScript_RequestQueueStart();
        do { ((void (*)(u32))context[3])(1); } while (EventScript_IsQueueActive() != 0);
        WorldMap_RunScreenFade(context, 1);
        WorldMap_ExitAndRequestScene(context, 9);
        goto after;
four:
        EventScript_RequestQueueStart();
        do { ((void (*)(u32))context[3])(1); } while (EventScript_IsQueueActive() != 0);
        sceneSelector = EventScript_GetSceneActionMode();
        if (sceneSelector == 4) {
            ret = 1;
            goto after;
        }
other:
        WorldMap_PlayFlaggedMusicAndEffect(context);
        WorldMap_RunScreenFade(context, 1);
        if (sceneSelector != 3) SaveData_SetFlag(0x7c2, 1);
        WorldMap_ExitAndRequestScene(context, sceneSelector);
after:
        if ((ret & 1) != 0) {
            if (UiWindow_PreparePendingEntryResults() == 1) {
                WorldMap_FadeOutAndUnloadMusic(context, 0x1e);
                if (UiWindow_RunEntryResultSequenceAndWait(context) == 1) WorldMap_LoadAndStartMusic(context, 0x26);
            }
        }
        gWorldMap->b8391 = savedUpdateState;
        if (savedUpdateState != 0) WorldMap_SetNodeInfoPanelVisible(1);
        WorldMap_SetMenuButtonVisible(1);
    }
    return ret;
}
