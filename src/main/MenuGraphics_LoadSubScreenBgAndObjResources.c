#include "types.h"

typedef struct {
    u8 pad[0xc];
    void (*f0c)(s32);
} O;

typedef struct {
    u8 pad[0x18];
    u8 *f18;
} C;

extern u32 gMenuGraphicsSubScreenMenuBgPaletteResource[];
extern u32 gMenuGraphicsSubScreenMenuBg0CharacterResource[];
extern C gMenuGraphicsSubScreenMenuBg0TilemapResource;
extern u32 gMenuGraphicsSubScreenMenuBg2TilemapResource[];
extern u32 gMenuGraphicsSubScreenMenuObjPaletteResource[];
extern u32 gMenuGraphicsSubScreenMenuSpriteResource[];
/* two 22-entry rows each, 0x2c bytes apart */
extern u16 gMenuGraphicsSubScreenVariant1TilemapRow0[];
extern u16 gMenuGraphicsSubScreenVariant0TilemapRow0[];
extern u8 gMenuGraphicsSubScreenPositionAndSpacingPrefix[];

extern void MI_CpuFill8(void *p, s32 v, u32 n);
extern void MenuGraphics_BeginResourceLoad(void *p, s32 a, s32 b);
extern s32 MenuGraphics_FinishResourceLoad(void *p);
extern s32 MenuGraphics_FinishCharacterLoad(void *p);
extern s32 MenuGraphics_FinishTilemapLoad(void *p);
extern s32 MenuGraphics_FinishSpriteLoad(void *p);
extern void MI_CpuCopy8(void *src, void *dst, u32 n);
extern s32 SaveData_GetByteVariable(s32 a);
extern u8 *SaveData_GetMainBlock(void);
extern void MenuGraphics_ApplySubBgTilemapVariant(void *o, s32 f);
extern void MenuGraphics_UploadSubBgPalette(void *p);
extern void MenuGraphics_UploadSubBgCharacters(void *p, s32 a);
extern void MenuGraphics_UploadSubBgTilemap(void *p, s32 a);
extern void MenuGraphics_UploadSubObjPalette(void *p);
extern void MenuGraphics_UploadSubObjTextures(void *p);
extern void MenuGraphics_LoadSubResourcePositions(void *o, s32 a, void *b);

void MenuGraphics_LoadSubScreenBgAndObjResources(O *o)
{
    s32 m1;
    s32 i;

    MI_CpuFill8(gMenuGraphicsSubScreenMenuBgPaletteResource, 0, 0x24);
    gMenuGraphicsSubScreenMenuBgPaletteResource[6] = -1;
    gMenuGraphicsSubScreenMenuBgPaletteResource[7] = 5;
    MI_CpuFill8(gMenuGraphicsSubScreenMenuBg0CharacterResource, 0, 0x24);
    m1 = -1;
    gMenuGraphicsSubScreenMenuBg0CharacterResource[7] = m1;
    MI_CpuFill8(&gMenuGraphicsSubScreenMenuBg0TilemapResource, 0, 0x28);
    ((u32 *)&gMenuGraphicsSubScreenMenuBg0TilemapResource)[7] = m1;
    ((u32 *)&gMenuGraphicsSubScreenMenuBg0TilemapResource)[8] = 5;
    MI_CpuFill8(gMenuGraphicsSubScreenMenuBg2TilemapResource, 0, 0x28);
    gMenuGraphicsSubScreenMenuBg2TilemapResource[7] = m1;
    gMenuGraphicsSubScreenMenuBg2TilemapResource[8] = 5;
    MI_CpuFill8(gMenuGraphicsSubScreenMenuObjPaletteResource, 0, 0x24);
    gMenuGraphicsSubScreenMenuObjPaletteResource[6] = m1;
    gMenuGraphicsSubScreenMenuObjPaletteResource[7] = 5;
    MI_CpuFill8(gMenuGraphicsSubScreenMenuSpriteResource, 0, 0x28);
    gMenuGraphicsSubScreenMenuSpriteResource[7] = m1;
    gMenuGraphicsSubScreenMenuSpriteResource[8] = 5;

    MenuGraphics_BeginResourceLoad(gMenuGraphicsSubScreenMenuBgPaletteResource, 0xb, 2);
    MenuGraphics_BeginResourceLoad(gMenuGraphicsSubScreenMenuBg0CharacterResource, 0xc, 0);
    MenuGraphics_BeginResourceLoad(&gMenuGraphicsSubScreenMenuBg0TilemapResource, 0xd, 2);
    MenuGraphics_BeginResourceLoad(gMenuGraphicsSubScreenMenuBg2TilemapResource, 0xe, 2);
    MenuGraphics_BeginResourceLoad(gMenuGraphicsSubScreenMenuObjPaletteResource, 0xf, 2);
    MenuGraphics_BeginResourceLoad(gMenuGraphicsSubScreenMenuSpriteResource, 0x10, 0);

    for (;;) {
        o->f0c(1);
        if (MenuGraphics_FinishResourceLoad(gMenuGraphicsSubScreenMenuBgPaletteResource) == 0) continue;
        if (MenuGraphics_FinishCharacterLoad(gMenuGraphicsSubScreenMenuBg0CharacterResource) == 0) continue;
        if (MenuGraphics_FinishTilemapLoad(&gMenuGraphicsSubScreenMenuBg0TilemapResource) == 0) continue;
        if (MenuGraphics_FinishTilemapLoad(gMenuGraphicsSubScreenMenuBg2TilemapResource) == 0) continue;
        if (MenuGraphics_FinishResourceLoad(gMenuGraphicsSubScreenMenuObjPaletteResource) == 0) continue;
        if (MenuGraphics_FinishSpriteLoad(gMenuGraphicsSubScreenMenuSpriteResource) == 0) continue;
        break;
    }

    MI_CpuCopy8(gMenuGraphicsSubScreenMenuBg0TilemapResource.f18 + 0x188 + 0x400, gMenuGraphicsSubScreenVariant1TilemapRow0, 0x2c);
    MI_CpuCopy8(gMenuGraphicsSubScreenMenuBg0TilemapResource.f18 + 0x1c8 + 0x400, gMenuGraphicsSubScreenVariant1TilemapRow0 + 22, 0x2c);
    MI_CpuCopy8(gMenuGraphicsSubScreenMenuBg0TilemapResource.f18 + 0x188 + 0x400, gMenuGraphicsSubScreenVariant0TilemapRow0, 0x2c);
    MI_CpuCopy8(gMenuGraphicsSubScreenMenuBg0TilemapResource.f18 + 0x1c8 + 0x400, gMenuGraphicsSubScreenVariant0TilemapRow0 + 22, 0x2c);

    {
        i = 0;
        goto lcond;
    lbody:
        gMenuGraphicsSubScreenVariant0TilemapRow0[i] = (gMenuGraphicsSubScreenVariant0TilemapRow0[i] & 0xfff) + 0x3f | 0x2000;
        ((u16 *)((u8 *)gMenuGraphicsSubScreenVariant0TilemapRow0 + 0x2c))[i] = (((u16 *)((u8 *)gMenuGraphicsSubScreenVariant0TilemapRow0 + 0x2c))[i] & 0xfff) + 0x3f | 0x2000;
        gMenuGraphicsSubScreenVariant1TilemapRow0[i] = (gMenuGraphicsSubScreenVariant1TilemapRow0[i] & 0xfff) + 0x7f | 0x2000;
        ((u16 *)((u8 *)gMenuGraphicsSubScreenVariant1TilemapRow0 + 0x2c))[i] = (((u16 *)((u8 *)gMenuGraphicsSubScreenVariant1TilemapRow0 + 0x2c))[i] & 0xfff) + 0x7f | 0x2000;
        i++;
    lcond:
        if (i < 0x16) goto lbody;
    }

    if (SaveData_GetByteVariable(0xc3) != 0) {
        s32 f;
        if ((((u32)(SaveData_GetMainBlock() + 0x2000)[0xa8d] << 28) >> 31) != 1) {
            f = 1;
        } else {
            f = 0;
        }
        MenuGraphics_ApplySubBgTilemapVariant(gMenuGraphicsSubScreenMenuBg0TilemapResource.f18, f);
    }

    MenuGraphics_UploadSubBgPalette(gMenuGraphicsSubScreenMenuBgPaletteResource);
    MenuGraphics_UploadSubBgCharacters(gMenuGraphicsSubScreenMenuBg0CharacterResource, 0);
    MenuGraphics_UploadSubBgTilemap(&gMenuGraphicsSubScreenMenuBg0TilemapResource, 0);
    MenuGraphics_UploadSubBgTilemap(gMenuGraphicsSubScreenMenuBg2TilemapResource, 2);
    MenuGraphics_UploadSubObjPalette(gMenuGraphicsSubScreenMenuObjPaletteResource);
    MenuGraphics_UploadSubObjTextures(gMenuGraphicsSubScreenMenuSpriteResource);
    MenuGraphics_LoadSubResourcePositions(o, 0, gMenuGraphicsSubScreenPositionAndSpacingPrefix);
}
