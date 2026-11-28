#include "types.h"
typedef struct {
    u8 pad[0x9c];
    u8 f0 : 1;
    u8 f1 : 7;
    u8 pad2[4];
    u8 g0 : 3;
    u8 g3 : 1;
    u8 g4 : 4;
} Obj;
extern u8 *gWorldMap;
extern Obj *Auction_GetSavedState(void);
extern s32 SaveData_GetByteVariable(s32 x);
extern s32 SaveData_GetCalendarMonth(void);
extern void SaveData_SetByteVariable(s32 a, s32 b);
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
extern void WorldMap_ShowMessageWaitInput(s32 a, s32 b, s32 c);
extern void WorldMap_CreateCursorAreaLabel(void);
extern void WorldMap_AssignAuctionBidders(void);

#define S gWorldMap
#define OBJ50 (*(s32 *)(*(u8 **)(S + 0x1bc) + 0x50))

void WorldMap_UpdateAuctionState(s32 a) {
    Obj *o = Auction_GetSavedState();
    s32 r;
    if (SaveData_GetByteVariable(0xc3) == 0) return;
    if (o->f0 == 0) {
        r = SaveData_GetByteVariable(0xc3);
        if (r != SaveData_GetCalendarMonth()) return;
        WorldMap_PlaySound(0x8006);
        OBJ50 = 0;
        WorldMap_SetMenuButtonVisible(0);
        WorldMap_DestroyNodeLabel(0);
        if (*(s8 *)(S + 0x8393) != 0) WorldMap_SetAreaInfoPanelVisible(0);
        if (*(s8 *)(S + 0x8390) != 0) {
            *(u8 *)(S + 0x8392) = 0;
            WorldMap_SetNodeInfoPanelVisible(0);
        }
        WorldMap_DestroyAreaLabel();
        WorldMap_ResetAuctionPhaseFlags();
        WorldMap_ResetAuctions();
        o->f0 = 1;
        o->g3 = 1;
        WorldMap_ShowMessageWaitInput(a, 0xabe1, 0x4a);
        if (EventScript_GetWorldMapShipLineTravelMode() == 0) {
            WorldMap_SetMenuButtonVisible(1);
            OBJ50 = 1;
        }
        if (*(s8 *)(S + 0x8393) != 0) {
            WorldMap_CreateCursorAreaLabel();
            WorldMap_SetAreaInfoPanelVisible(1);
        }
        if (*(s8 *)(S + 0x8390) != 0) WorldMap_SetNodeInfoPanelVisible(1);
        *(s16 *)(S + 0x10a) = -1;
    } else {
        r = SaveData_GetByteVariable(0xc3);
        if (r == SaveData_GetCalendarMonth()) return;
        WorldMap_PlaySound(0x8006);
        OBJ50 = 0;
        WorldMap_SetMenuButtonVisible(0);
        WorldMap_DestroyNodeLabel(0);
        if (*(s8 *)(S + 0x8393) != 0) WorldMap_SetAreaInfoPanelVisible(0);
        if (*(s8 *)(S + 0x8390) != 0) {
            *(u8 *)(S + 0x8392) = 0;
            WorldMap_SetNodeInfoPanelVisible(0);
        }
        WorldMap_DestroyAreaLabel();
        o->f0 = 0;
        o->g3 = 0;
        SaveData_SetByteVariable(0x1b3, 1);
        WorldMap_AssignAuctionBidders();
        WorldMap_ShowMessageWaitInput(a, 0xabe2, 0x4a);
        if (EventScript_GetWorldMapShipLineTravelMode() == 0) {
            OBJ50 = 1;
            WorldMap_SetMenuButtonVisible(1);
        }
        if (*(s8 *)(S + 0x8393) != 0) {
            WorldMap_CreateCursorAreaLabel();
            WorldMap_SetAreaInfoPanelVisible(1);
        }
        if (*(s8 *)(S + 0x8390) != 0) WorldMap_SetNodeInfoPanelVisible(1);
        *(s16 *)(S + 0x10a) = -1;
        MenuWidget_ProcessDeferredEntryStateUpdates();
    }
}
