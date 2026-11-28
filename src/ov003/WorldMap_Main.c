#include "types.h"
extern u8 *gWorldMap;
extern s8 gWorldMapMainMenuResumeState;
extern s8 gWorldMapSaveLoadOptionsMenuResumeState;
extern s8 gWorldMapAreaPointIndices[];
extern u32 SaveData_GetByteVariable();
extern void WorldMap_EnableAreaEntry();
extern u32 SaveData_GetFlag();
extern void SaveData_AdvanceCalendarDays();
extern void SaveData_SetFlag();
extern u32 EventScript_GetWorldMapShipLineTravelMode();
extern void WorldMap_PrepareShipLineTravel();
extern void Task_ReplaceFunctionAndRestart();
extern void WorldMap_ShipLineTravelTask();
extern void WorldMap_ClampScrollOffsetToCursor();
extern void WorldMap_ClampScrollOffset();
extern void WorldMap_ReleaseListedEffects();
extern void WorldMap_CreateEffectList();
extern void WorldMap_UpdateCursorAreaInfo();
extern void WorldMap_RunScreenFade();
extern void WorldMap_BuildAreaJumpList();
extern u32 Pad_GetPressed();
extern u32 Pad_GetHeld();
extern u32 Pad_GetRepeat();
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
    u8 pad0[0xd8];
    u32 d8;
    u8 pad1[0x100 - 0xdc];
    s16 cur;
    u8 pad2[0x1bc - 0x102];
    u8 *p1bc;
} St;

typedef struct {
    u32 pad[3];
    void (*cb)(u32);
} Obj;

#define ST ((St *)gWorldMap)

void WorldMap_Main(Obj *obj)
{
    u32 r5, r6;
    u32 r7;
    s32 r8;
    u32 r9, r0;
    s32 sp4;
    u8 buf[2];

    SaveData_GetByteVariable(0x16);
    WorldMap_EnableAreaEntry();
    if (SaveData_GetFlag(0x7c2)) {
        SaveData_AdvanceCalendarDays(1);
        SaveData_SetFlag(0x7c2, 0);
    }
    if (EventScript_GetWorldMapShipLineTravelMode()) {
        WorldMap_PrepareShipLineTravel();
        Task_ReplaceFunctionAndRestart(obj, WorldMap_ShipLineTravelTask);
    }
    r7 = SaveData_GetByteVariable(0x14);
    if (r7 == 0 && gWorldMapMainMenuResumeState == 0 && gWorldMapSaveLoadOptionsMenuResumeState == 0) {
        WorldMap_ClampScrollOffsetToCursor();
        WorldMap_ClampScrollOffset();
        WorldMap_ReleaseListedEffects();
        WorldMap_CreateEffectList();
        WorldMap_UpdateCursorAreaInfo();
        WorldMap_RunScreenFade(obj, 0);
    }
    sp4 = 0;
    r8 = -1;
top:
    WorldMap_BuildAreaJumpList();
    {
        *(u32 *)(gWorldMap + 0x8460) = 0;
        *(u32 *)(gWorldMap + 0x8464) = 0x1f;
        *(u32 *)(gWorldMap + 0x8468) = 0;
        goto cond;
    body:
        {
            r9 = Pad_GetPressed();
            r5 = Pad_GetHeld();
            r6 = Pad_GetRepeat();
            r0 = Touch_GetFlags();
            if (r0 != 0) {
                if (r0 & 4) {
                    if (Touch_GetPos(buf + 1, buf)) {
                        r8 = ST->cur;
                    }
                } else if (r0 & 2) {
                    if (WorldMap_IsMenuButtonTouched()) {
                        r9 = 0x400;
                    } else if (r8 == ST->cur) {
                        r9 = 1;
                        Touch_ClearFlags();
                    }
                } else if (r0 & 1) {
                    r5 = WorldMap_AddTouchDirectionKeys(r5);
                }
            }
            WorldMap_HandleCursorInput(r5, r6, r9);
            if (r8 != ST->cur) {
                r8 = -1;
            }
            WorldMap_ClampScrollOffsetToCursor();
            WorldMap_ClampScrollOffset();
            WorldMap_UpdateCursorArea();
            WorldMap_UpdateCursorAreaInfo();
            if ((r9 & 0x400) || gWorldMapMainMenuResumeState > 0 || gWorldMapSaveLoadOptionsMenuResumeState > 0) {
                WorldMap_RunMenu(obj);
            }
            if ((r9 & 1) && WorldMap_IsAreaEntryEnabled(ST->cur)) {
                u32 t = SaveData_GetByteVariable(0x16);
                s32 c = ST->cur;
                if (c == t) {
                    *(u32 *)(ST->p1bc + 0x50) = 0;
                    sp4 = 1;
                    WorldMap_PlaySound(0x8002);
                    goto done;
                } else if (WorldMap_FindRoute(ST->d8, gWorldMapAreaPointIndices[t], gWorldMapAreaPointIndices[c], 0, 0)) {
                    *(u32 *)(ST->p1bc + 0x50) = 0;
                    WorldMap_PlaySound(1);
                    if (WorldMap_TravelWorldRoute(obj)) {
                        sp4 = 1;
                        WorldMap_PlaySound(0x8002);
                        goto done;
                    }
                    *(u32 *)(ST->p1bc + 0x50) = 1;
                }
            }
            WorldMap_FaceMarkerTowardCursor();
            WorldMap_UpdateAuctionState(obj);
            obj->cb(1);
        }
    cond:
        if (r7 == 0) goto body;
    done:
        WorldMap_RunAreaMap(obj, sp4);
        r7 = 0;
        goto top;
    }
}
