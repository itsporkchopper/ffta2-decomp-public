#include "types.h"
typedef struct { u32 pad[6]; s32 f18; s32 f1c; u32 f20; } S24;
typedef struct { u32 pad[7]; s32 f1c; s32 f20; u32 f24; } S28;
typedef struct { u32 pad[7]; s32 f1c; u32 fl : 1; } S24b;
extern S24 gMenuGraphicsSharedSubBgPaletteResource;
extern S24b gMenuGraphicsSharedSubBg0CharacterResource;
extern S28 gMenuGraphicsSharedSubBg0TilemapResource;
extern S28 gMenuGraphicsTilemapTemplateLoadState;
extern S28 gMenuGraphicsSharedSubBg0TilemapResource6;
extern S24 gMenuGraphicsSubDigitCharacterResource;
extern S24 gMenuGraphicsUnitStripObjPaletteResource;
extern S24 gMenuGraphicsSharedSubObjPaletteResource7;
extern S28 data_02130da0;
extern S28 data_02130d78;
extern struct { u32 pad[5]; s32 f14; } data_02130174;
extern struct { u8 pad[0x76d]; u8 f76d; } data_02130510;
extern void MI_CpuFill8(void *, s32, s32);
extern void MenuGraphics_BeginResourceLoad(void *, s32, s32);
extern void MenuGraphics_BeginSubResourcePositionLoad(void);
void MenuGraphics_BeginSharedSubResourceLoads(void)
{
    MI_CpuFill8(&gMenuGraphicsSharedSubBgPaletteResource, 0, 0x24);
    gMenuGraphicsSharedSubBgPaletteResource.f18 = -1;
    gMenuGraphicsSharedSubBgPaletteResource.f1c = 5;
    MI_CpuFill8(&gMenuGraphicsSharedSubBg0CharacterResource, 0, 0x24);
    gMenuGraphicsSharedSubBg0CharacterResource.f1c = -1;
    gMenuGraphicsSharedSubBg0CharacterResource.fl = 1;
    MI_CpuFill8(&gMenuGraphicsSharedSubBg0TilemapResource, 0, 0x28);
    gMenuGraphicsSharedSubBg0TilemapResource.f1c = -1;
    gMenuGraphicsSharedSubBg0TilemapResource.f20 = 5;
    MI_CpuFill8(&gMenuGraphicsTilemapTemplateLoadState, 0, 0x28);
    gMenuGraphicsTilemapTemplateLoadState.f1c = -1;
    gMenuGraphicsTilemapTemplateLoadState.f20 = 5;
    MI_CpuFill8(&gMenuGraphicsSharedSubBg0TilemapResource6, 0, 0x28);
    gMenuGraphicsSharedSubBg0TilemapResource6.f1c = -1;
    gMenuGraphicsSharedSubBg0TilemapResource6.f20 = 5;
    MI_CpuFill8(&gMenuGraphicsSubDigitCharacterResource, 0, 0x24);
    gMenuGraphicsSubDigitCharacterResource.f1c = -1;
    MI_CpuFill8(&gMenuGraphicsUnitStripObjPaletteResource, 0, 0x24);
    gMenuGraphicsUnitStripObjPaletteResource.f18 = -1;
    gMenuGraphicsUnitStripObjPaletteResource.f1c = 5;
    if (data_02130174.f14 != 0xd) gMenuGraphicsUnitStripObjPaletteResource.f20 |= 1;
    gMenuGraphicsUnitStripObjPaletteResource.f1c = 5;
    MI_CpuFill8(&gMenuGraphicsSharedSubObjPaletteResource7, 0, 0x24);
    gMenuGraphicsSharedSubObjPaletteResource7.f18 = -1;
    gMenuGraphicsSharedSubObjPaletteResource7.f1c = 5;
    gMenuGraphicsSharedSubObjPaletteResource7.f20 |= 1;
    gMenuGraphicsSharedSubObjPaletteResource7.f1c = 5;
    MI_CpuFill8(&data_02130da0, 0, 0x28);
    data_02130da0.f1c = -1;
    data_02130da0.f20 = 5;
    if (data_02130174.f14 != 0xd) data_02130da0.f24 |= 1;
    data_02130da0.f20 = 5;
    MI_CpuFill8(&data_02130d78, 0, 0x28);
    data_02130d78.f1c = -1;
    data_02130d78.f20 = 5;
    data_02130d78.f24 |= 1;
    data_02130d78.f20 = 5;
    MenuGraphics_BeginResourceLoad(&gMenuGraphicsSharedSubBgPaletteResource, 0, 2);
    MenuGraphics_BeginResourceLoad(&gMenuGraphicsSharedSubBg0CharacterResource, 1, 2);
    if (data_02130510.f76d == 0) {
        MenuGraphics_BeginResourceLoad(&gMenuGraphicsSharedSubBg0TilemapResource, 2, 2);
    } else {
        MenuGraphics_BeginResourceLoad(&gMenuGraphicsSharedSubBg0TilemapResource, 9, 2);
    }
    MenuGraphics_BeginResourceLoad(&gMenuGraphicsTilemapTemplateLoadState, 3, 2);
    if (data_02130174.f14 != 0xc && data_02130174.f14 != 0xd) {
        MenuGraphics_BeginResourceLoad(&gMenuGraphicsSharedSubBg0TilemapResource6, 6, 2);
    }
    MenuGraphics_BeginResourceLoad(&gMenuGraphicsSubDigitCharacterResource, 1, 2);
    if (data_02130510.f76d == 0) {
        MenuGraphics_BeginResourceLoad(&gMenuGraphicsUnitStripObjPaletteResource, 4, 2);
    } else {
        MenuGraphics_BeginResourceLoad(&gMenuGraphicsUnitStripObjPaletteResource, 0xa, 2);
    }
    if (data_02130174.f14 != 0xd) {
        MenuGraphics_BeginResourceLoad(&gMenuGraphicsSharedSubObjPaletteResource7, 7, 2);
    }
    MenuGraphics_BeginResourceLoad(&data_02130da0, 5, 2);
    if (data_02130174.f14 != 0xd) {
        MenuGraphics_BeginResourceLoad(&data_02130d78, 8, 2);
    }
    MenuGraphics_BeginSubResourcePositionLoad();
}
