#include "types.h"

typedef struct {
    u8 pad0[0x20];
    s32 f20;
    u8 pad1[4];
    s32 f28;
    s32 f2c;
    u8 pad2[8];
    s32 f38;
    s32 f3c;
} G;

typedef struct {
    u8 pad[0x18];
    s32 f18;
    s32 f1c;
} A;

typedef struct {
    u8 pad[0x1c];
    s32 f1c;
    s32 f20;
    u32 b0 : 1;
    u32 b1 : 1;
    u32 b2 : 1;
} E;

extern G gItemInfoState;
extern A gItemInfoUnitTypeEquipmentPermissionPaletteLoad;
extern A gItemInfoUnitTypeEquipmentPermissionCharacterLoad;
extern E gItemInfoUnitTypeEquipmentPermissionBg0TilemapLoad[2];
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

void ItemInfo_RunUnitTypeEquipmentPermissionViewTask(u8 *o)
{
    s32 s;
    gItemInfoState.f20 = 1;
    gItemInfoState.f3c = 0;
    gItemInfoState.f2c = 0;
    Bg_ConfigureSubLayout(4);
    MI_CpuFill8(&gItemInfoUnitTypeEquipmentPermissionPaletteLoad, 0, 0x24);
    gItemInfoUnitTypeEquipmentPermissionPaletteLoad.f18 = -1;
    gItemInfoUnitTypeEquipmentPermissionPaletteLoad.f1c = 5;
    MI_CpuFill8(&gItemInfoUnitTypeEquipmentPermissionCharacterLoad, 0, 0x24);
    gItemInfoUnitTypeEquipmentPermissionCharacterLoad.f1c = -1;
    MI_CpuFill8(&gItemInfoUnitTypeEquipmentPermissionBg0TilemapLoad[0], 0, 0x28);
    gItemInfoUnitTypeEquipmentPermissionBg0TilemapLoad[0].f1c = -1;
    gItemInfoUnitTypeEquipmentPermissionBg0TilemapLoad[0].f20 = 5;
    gItemInfoUnitTypeEquipmentPermissionBg0TilemapLoad[0].b2 = 1;
    gItemInfoUnitTypeEquipmentPermissionBg0TilemapLoad[0].b0 = 1;
    MI_CpuFill8(&gItemInfoUnitTypeEquipmentPermissionBg0TilemapLoad[1], 0, 0x28);
    gItemInfoUnitTypeEquipmentPermissionBg0TilemapLoad[1].f1c = -1;
    gItemInfoUnitTypeEquipmentPermissionBg0TilemapLoad[1].f20 = 5;
    gItemInfoUnitTypeEquipmentPermissionBg0TilemapLoad[1].b2 = 1;
    gItemInfoUnitTypeEquipmentPermissionBg0TilemapLoad[1].b0 = 1;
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
        (*(void (**)(s32))(o + 0xc))(1);
    }
    s = 1;
    goto c1;
b1:
    (*(void (**)(s32))(o + 0xc))(s);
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
        (*(void (**)(s32))(o + 0xc))(1);
    }
    ItemInfo_UpdateUnitTypeEquipmentPermissionTilemaps();
    gItemInfoState.f3c = 1;
    goto c2;
b2:
    if (gItemInfoState.f38 != 0) {
        gItemInfoState.f38 = 0;
        ItemInfo_UpdateUnitTypeEquipmentPermissionTilemaps();
    }
    (*(void (**)(s32))(o + 0xc))(1);
c2:
    if (gItemInfoState.f2c == 0) goto b2;
    gItemInfoState.f20 = 0;
    gItemInfoState.f28 = 0;
}
