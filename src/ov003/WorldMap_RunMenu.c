#include "types.h"
extern u8 *gWorldMap;
extern s8 gWorldMapMainMenuChoiceIndexStorage;
extern s8 gWorldMapSaveLoadOptionsMenuResumeState;
extern s8 gWorldMapMainMenuResumeState;
extern s8 gWorldMapSaveLoadOptionsMenuChoiceIndexStorage;
extern void WorldMap_DestroyNodeLabel(s32 a);
extern void WorldMap_DestroyAreaLabel(void);
extern void WorldMap_SetMenuButtonVisible(u32 a);
extern void WorldMap_SetAreaInfoPanelVisible(u32 a);
extern void WorldMap_SetNodeInfoPanelVisible(u32 a);
extern s32 WorldMap_RunMainMenu(u32 a);
extern s32 WorldMap_RunSaveLoadOptionsMenu(u32 a);
extern void System_RunOptionsMenu(u32 a);
extern void Pad_ClearPressed(void);

void WorldMap_RunMenu(u32 a)
{
    WorldMap_DestroyNodeLabel(0);
    WorldMap_DestroyAreaLabel();
    *(u32 *)(*(u8 **)(gWorldMap + 0x1bc) + 0x50) = 0;
    WorldMap_SetMenuButtonVisible(0);
    if (*(s8 *)(gWorldMap + 0x8393) != 0) {
        WorldMap_SetAreaInfoPanelVisible(0);
    }
    if (*(s8 *)(gWorldMap + 0x8390) != 0) {
        WorldMap_SetNodeInfoPanelVisible(0);
    }
    while (1) {
        s32 r;
        if (gWorldMapSaveLoadOptionsMenuResumeState <= 0) {
            r = WorldMap_RunMainMenu(a);
            if (r == 0) {
                break;
            }
            if (r != 1) {
                continue;
            }
        }
        while (1) {
            r = WorldMap_RunSaveLoadOptionsMenu(a);
            if (r == 0) {
                break;
            }
            if (r != 1) {
                continue;
            }
            System_RunOptionsMenu(a);
        }
    }
    gWorldMapMainMenuChoiceIndexStorage = 0;
    gWorldMapSaveLoadOptionsMenuChoiceIndexStorage = 0;
    gWorldMapMainMenuResumeState = 0;
    gWorldMapSaveLoadOptionsMenuResumeState = 0;
    *(s16 *)(gWorldMap + 0x104) = -1;
    *(s16 *)(gWorldMap + 0x10a) = -1;
    WorldMap_SetMenuButtonVisible(1);
    *(u32 *)(*(u8 **)(gWorldMap + 0x1bc) + 0x50) = 1;
    if (*(s8 *)(gWorldMap + 0x8393) != 0) {
        WorldMap_SetAreaInfoPanelVisible(1);
    }
    if (*(s8 *)(gWorldMap + 0x8390) != 0) {
        WorldMap_SetNodeInfoPanelVisible(1);
    }
    Pad_ClearPressed();
}
