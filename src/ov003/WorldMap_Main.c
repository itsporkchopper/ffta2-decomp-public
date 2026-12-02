#include "task.h"
#include "pad.h"
#include "world_map_state.h"
extern WorldMapState *gWorldMap;
extern s8 gWorldMapMainMenuResumeState;
extern s8 gWorldMapSaveLoadOptionsMenuResumeState;
extern s8 gWorldMapAreaPointIndices[];
extern u32 SaveData_GetByteVariable();
extern void WorldMap_EnableAreaEntry(u32 n);
extern u32 SaveData_GetFlag();
extern void SaveData_AdvanceCalendarDays();
extern void SaveData_SetFlag();
extern u32 EventScript_GetWorldMapShipLineTravelMode();
extern void WorldMap_PrepareShipLineTravel();
extern void WorldMap_ShipLineTravelTask(TaskRecord *task);
extern void WorldMap_ClampScrollOffsetToCursor();
extern void WorldMap_ClampScrollOffset();
extern void WorldMap_ReleaseListedEffects();
extern void WorldMap_CreateEffectList();
extern void WorldMap_UpdateCursorAreaInfo();
extern void WorldMap_RunScreenFade();
extern void WorldMap_BuildAreaJumpList();



extern u32 Touch_GetFlags();
extern u32 Touch_GetPos();
extern u32 WorldMap_IsMenuButtonTouched();
extern void Touch_ClearFlags();
extern u32 WorldMap_AddTouchDirectionKeys();
extern void WorldMap_HandleCursorInput();
extern void WorldMap_UpdateCursorArea();
extern void WorldMap_RunMenu();
extern u32 WorldMap_IsAreaEntryEnabled();
extern void WorldMap_PlaySound();
extern u32 WorldMap_FindRoute();
extern u32 WorldMap_TravelWorldRoute();
extern void WorldMap_FaceMarkerTowardCursor();
extern void WorldMap_UpdateAuctionState();
extern void WorldMap_RunAreaMap();


typedef struct {
    u32 pad[3];
    void (*yieldFrames)(u32);
} WorldMapTaskContextView;


void WorldMap_Main(WorldMapTaskContextView *task)
{
    u32 heldKeys, cycleKeys;
    u32 r7;
    s32 touchedAreaId;
    u32 pressedKeys, touchFlags;
    s32 animateAreaEntry;
    u8 touchPos[2];
    WorldMap_EnableAreaEntry(SaveData_GetByteVariable(0x16));
    if (SaveData_GetFlag(0x7c2)) {
        SaveData_AdvanceCalendarDays(1);
        SaveData_SetFlag(0x7c2, 0);
    }
    if (EventScript_GetWorldMapShipLineTravelMode()) {
        WorldMap_PrepareShipLineTravel();
        Task_ReplaceFunctionAndRestart((TaskRecord *)task, (u32)WorldMap_ShipLineTravelTask);
    }
    r7 = SaveData_GetByteVariable(0x14);
    if (r7 == 0 && gWorldMapMainMenuResumeState == 0 && gWorldMapSaveLoadOptionsMenuResumeState == 0) {
        WorldMap_ClampScrollOffsetToCursor();
        WorldMap_ClampScrollOffset();
        WorldMap_ReleaseListedEffects();
        WorldMap_CreateEffectList();
        WorldMap_UpdateCursorAreaInfo();
        WorldMap_RunScreenFade(task, 0);
    }
    animateAreaEntry = 0;
    touchedAreaId = -1;
top:
    WorldMap_BuildAreaJumpList();
    {
        gWorldMap->areaPulseUpdatePhase = 0;
        gWorldMap->areaPulseIntensityWeight = 0x1f;
        gWorldMap->areaPulseIncreasing = 0;
        goto cond;
    body:
        {
            pressedKeys = Pad_GetPressed();
            heldKeys = Pad_GetHeld();
            cycleKeys = Pad_GetRepeat();
            touchFlags = Touch_GetFlags();
            if (touchFlags != 0) {
                if (touchFlags & 4) {
                    if (Touch_GetPos(touchPos + 1, touchPos)) {
                        touchedAreaId = gWorldMap->cursorAreaId;
                    }
                } else if (touchFlags & 2) {
                    if (WorldMap_IsMenuButtonTouched()) {
                        pressedKeys = 0x400;
                    } else if (touchedAreaId == gWorldMap->cursorAreaId) {
                        pressedKeys = 1;
                        Touch_ClearFlags();
                    }
                } else if (touchFlags & 1) {
                    heldKeys = WorldMap_AddTouchDirectionKeys(heldKeys);
                }
            }
            WorldMap_HandleCursorInput(heldKeys, cycleKeys, pressedKeys);
            if (touchedAreaId != gWorldMap->cursorAreaId) {
                touchedAreaId = -1;
            }
            WorldMap_ClampScrollOffsetToCursor();
            WorldMap_ClampScrollOffset();
            WorldMap_UpdateCursorArea();
            WorldMap_UpdateCursorAreaInfo();
            if ((pressedKeys & 0x400) || gWorldMapMainMenuResumeState > 0 || gWorldMapSaveLoadOptionsMenuResumeState > 0) {
                WorldMap_RunMenu(task);
            }
            if ((pressedKeys & 1) && WorldMap_IsAreaEntryEnabled(gWorldMap->cursorAreaId)) {
                u32 currentAreaId = SaveData_GetByteVariable(0x16);
                s32 cursorAreaId = gWorldMap->cursorAreaId;
                if (cursorAreaId == currentAreaId) {
                    gWorldMap->cursorEffectSlot->playbackAndDrawingEnabled = 0;
                    animateAreaEntry = 1;
                    WorldMap_PlaySound(0x8002);
                    goto done;
                } else if (WorldMap_FindRoute(gWorldMap->worldPointData, gWorldMapAreaPointIndices[currentAreaId], gWorldMapAreaPointIndices[cursorAreaId], 0, 0)) {
                    gWorldMap->cursorEffectSlot->playbackAndDrawingEnabled = 0;
                    WorldMap_PlaySound(1);
                    if (WorldMap_TravelWorldRoute(task)) {
                        animateAreaEntry = 1;
                        WorldMap_PlaySound(0x8002);
                        goto done;
                    }
                    gWorldMap->cursorEffectSlot->playbackAndDrawingEnabled = 1;
                }
            }
            WorldMap_FaceMarkerTowardCursor();
            WorldMap_UpdateAuctionState(task);
            task->yieldFrames(1);
        }
    cond:
        if (r7 == 0) goto body;
    done:
        WorldMap_RunAreaMap(task, animateAreaEntry);
        r7 = 0;
        goto top;
    }
}
