#include "types.h"

typedef struct {
    u8 pad0[0x20];
    s32 taskActive;
    u8 pad1[4];
    s32 permissionViewRequested;
    s32 shutdownRequested;
    u8 pad2[8];
    s32 fullRefreshRequested;
    s32 ready;
} ItemInfoPermissionViewStatePrefixView;

typedef struct {
    u8 pad[0x18];
    s32 f18;
    s32 f1c;
} A;

typedef struct {
    u8 pad[0x1c];
    s32 screenOffset;
    s32 allocationHeapId;
    u32 heapIdOverrideEnabled : 1;
    u32 b1 : 1;
    u32 useResourceHeap : 1;
} ItemInfoPermissionTilemapLoadRecordView;

extern ItemInfoPermissionViewStatePrefixView gItemInfoState;
extern A gItemInfoUnitTypeEquipmentPermissionPaletteLoad;
extern A gItemInfoUnitTypeEquipmentPermissionCharacterLoad;
extern ItemInfoPermissionTilemapLoadRecordView gItemInfoUnitTypeEquipmentPermissionBg0TilemapLoad[2];
extern void Bg_ConfigureSubLayout(s32);
extern void MI_CpuFill8(void *, s32, s32);
extern void MenuGraphics_BeginResourceLoad(void *, s32, s32);
extern void ItemInfo_BeginSharedGraphicsLoad(void);
extern s32 MenuGraphics_FinishResourceLoad(void *);
extern s32 MenuGraphics_FinishCharacterLoad(void *);
extern s32 MenuGraphics_FinishTilemapLoad(void *);
extern s32 ItemInfo_PollSharedGraphicsLoad(void);
extern void MenuGraphics_QueueSubBgPalette(void *);
extern void MenuGraphics_QueueSubBgCharacters(void *, s32);
extern void MenuGraphics_QueueSubBgTilemap(void *, s32);
extern s32 MenuGraphics_PollPaletteTransfer(void *);
extern s32 MenuGraphics_PollCharacterTransfer(void *);
extern s32 MenuGraphics_PollTilemapTransfer(void *);
extern void ItemInfo_UpdateUnitTypeEquipmentPermissionTilemaps(void);

void ItemInfo_RunUnitTypeEquipmentPermissionViewTask(u8 *task)
{
    s32 s;
    gItemInfoState.taskActive = 1;
    gItemInfoState.ready = 0;
    gItemInfoState.shutdownRequested = 0;
    Bg_ConfigureSubLayout(4);
    MI_CpuFill8(&gItemInfoUnitTypeEquipmentPermissionPaletteLoad, 0, 0x24);
    gItemInfoUnitTypeEquipmentPermissionPaletteLoad.f18 = -1;
    gItemInfoUnitTypeEquipmentPermissionPaletteLoad.f1c = 5;
    MI_CpuFill8(&gItemInfoUnitTypeEquipmentPermissionCharacterLoad, 0, 0x24);
    gItemInfoUnitTypeEquipmentPermissionCharacterLoad.f1c = -1;
    MI_CpuFill8(&gItemInfoUnitTypeEquipmentPermissionBg0TilemapLoad[0], 0, 0x28);
    gItemInfoUnitTypeEquipmentPermissionBg0TilemapLoad[0].screenOffset = -1;
    gItemInfoUnitTypeEquipmentPermissionBg0TilemapLoad[0].allocationHeapId = 5;
    gItemInfoUnitTypeEquipmentPermissionBg0TilemapLoad[0].useResourceHeap = 1;
    gItemInfoUnitTypeEquipmentPermissionBg0TilemapLoad[0].heapIdOverrideEnabled = 1;
    MI_CpuFill8(&gItemInfoUnitTypeEquipmentPermissionBg0TilemapLoad[1], 0, 0x28);
    gItemInfoUnitTypeEquipmentPermissionBg0TilemapLoad[1].screenOffset = -1;
    gItemInfoUnitTypeEquipmentPermissionBg0TilemapLoad[1].allocationHeapId = 5;
    gItemInfoUnitTypeEquipmentPermissionBg0TilemapLoad[1].useResourceHeap = 1;
    gItemInfoUnitTypeEquipmentPermissionBg0TilemapLoad[1].heapIdOverrideEnabled = 1;
    MenuGraphics_BeginResourceLoad(&gItemInfoUnitTypeEquipmentPermissionPaletteLoad, 0x41, 2);
    MenuGraphics_BeginResourceLoad(&gItemInfoUnitTypeEquipmentPermissionCharacterLoad, 0x42, 2);
    MenuGraphics_BeginResourceLoad(&gItemInfoUnitTypeEquipmentPermissionBg0TilemapLoad[0], 0x43, 2);
    MenuGraphics_BeginResourceLoad(&gItemInfoUnitTypeEquipmentPermissionBg0TilemapLoad[1], 0x44, 2);
    ItemInfo_BeginSharedGraphicsLoad();
    for (;;) {
        if (MenuGraphics_FinishResourceLoad(&gItemInfoUnitTypeEquipmentPermissionPaletteLoad) != 0
            && MenuGraphics_FinishCharacterLoad(&gItemInfoUnitTypeEquipmentPermissionCharacterLoad) != 0
            && MenuGraphics_FinishTilemapLoad(&gItemInfoUnitTypeEquipmentPermissionBg0TilemapLoad[0]) != 0
            && MenuGraphics_FinishTilemapLoad(&gItemInfoUnitTypeEquipmentPermissionBg0TilemapLoad[1]) != 0) break;
        (*(void (**)(s32))(task + 0xc))(1);
    }
    s = 1;
    goto c1;
b1:
    (*(void (**)(s32))(task + 0xc))(s);
c1:
    if (ItemInfo_PollSharedGraphicsLoad() == 0) goto b1;
    MenuGraphics_QueueSubBgPalette(&gItemInfoUnitTypeEquipmentPermissionPaletteLoad);
    MenuGraphics_QueueSubBgCharacters(&gItemInfoUnitTypeEquipmentPermissionCharacterLoad, 0);
    MenuGraphics_QueueSubBgTilemap(&gItemInfoUnitTypeEquipmentPermissionBg0TilemapLoad[0], 0);
    MenuGraphics_QueueSubBgTilemap(&gItemInfoUnitTypeEquipmentPermissionBg0TilemapLoad[1], 2);
    for (;;) {
        if (MenuGraphics_PollPaletteTransfer(&gItemInfoUnitTypeEquipmentPermissionPaletteLoad) != 0
            && MenuGraphics_PollCharacterTransfer(&gItemInfoUnitTypeEquipmentPermissionCharacterLoad) != 0
            && MenuGraphics_PollTilemapTransfer(&gItemInfoUnitTypeEquipmentPermissionBg0TilemapLoad[0]) != 0
            && MenuGraphics_PollTilemapTransfer(&gItemInfoUnitTypeEquipmentPermissionBg0TilemapLoad[1]) != 0) break;
        (*(void (**)(s32))(task + 0xc))(1);
    }
    ItemInfo_UpdateUnitTypeEquipmentPermissionTilemaps();
    gItemInfoState.ready = 1;
    goto c2;
b2:
    if (gItemInfoState.fullRefreshRequested != 0) {
        gItemInfoState.fullRefreshRequested = 0;
        ItemInfo_UpdateUnitTypeEquipmentPermissionTilemaps();
    }
    (*(void (**)(s32))(task + 0xc))(1);
c2:
    if (gItemInfoState.shutdownRequested == 0) goto b2;
    gItemInfoState.taskActive = 0;
    gItemInfoState.permissionViewRequested = 0;
}
