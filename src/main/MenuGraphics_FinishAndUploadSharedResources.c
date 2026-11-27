#include "types.h"
typedef struct { u32 pad[6]; u8 *f18; s32 f1c; } S24;
extern struct { u32 pad[3]; u32 fc; u32 f10; s32 f14; } gMenuGraphicsSubDisplayTransitionOffsetX;
extern u8 gMenuGraphicsSharedSubBgPaletteResource[], gMenuGraphicsSharedSubBg0CharacterResource[], gMenuGraphicsSharedSubBg0TilemapResource6[], gMenuGraphicsSharedSubBg0TilemapResource[];
extern S24 gMenuGraphicsTilemapTemplateLoadState;
extern S24 gMenuGraphicsSubDigitCharacterResource;
extern u8 gMenuGraphicsSharedSubObjPaletteResource7[], gMenuGraphicsUnitStripObjPaletteResource[], gMenuGraphicsSharedSubObjResource8LoadPrefix[], gMenuGraphicsSharedSubObjResource5LoadPrefix[];
extern u8 gMenuGraphicsUpperSubDisplayTextTilemapBackup[], gMenuGraphicsLowerSubDisplayTextTilemapBackup[];
extern s32 MenuGraphics_FinishResourceLoad(void *);
extern void MenuGraphics_UploadSubBgPalette(void *);
extern s32 MenuGraphics_FinishCharacterLoad(void *);
extern void MenuGraphics_UploadSubBgCharacters(void *, s32);
extern s32 MenuGraphics_FinishTilemapLoad(void *);
extern void MenuGraphics_UploadSubBgTilemap(void *, s32);
extern void MI_CpuCopy8(void *, void *, s32);
extern void MenuGraphics_ReleaseSubBgTilemap(void *, s32, s32);
extern s32 SubBgChar_AllocTiles(s32, s32);
extern void DC_FlushRange(void *, s32);
extern void GXS_LoadBG1Char(void *, s32, s32);
extern void Mem_FreeThunk(void *);
extern void MenuGraphics_UploadSubObjPalette(void *);
extern s32 MenuGraphics_FinishSpriteLoad(void *);
extern void MenuGraphics_UploadSubObjTextures(void *);
extern s32 MenuGraphics_PollSubResourcePositionLoad(void);
s32 MenuGraphics_FinishAndUploadSharedResources(void)
{
    s32 r = 1;
    if (gMenuGraphicsSubDisplayTransitionOffsetX.fc == 0) return 0;
    if (MenuGraphics_FinishResourceLoad(gMenuGraphicsSharedSubBgPaletteResource) == 0) r = 0;
    else MenuGraphics_UploadSubBgPalette(gMenuGraphicsSharedSubBgPaletteResource);
    if (MenuGraphics_FinishCharacterLoad(gMenuGraphicsSharedSubBg0CharacterResource) == 0) r = 0;
    else MenuGraphics_UploadSubBgCharacters(gMenuGraphicsSharedSubBg0CharacterResource, 0);
    if (gMenuGraphicsSubDisplayTransitionOffsetX.f14 != 0xc && gMenuGraphicsSubDisplayTransitionOffsetX.f14 != 0xd) {
        if (MenuGraphics_FinishTilemapLoad(gMenuGraphicsSharedSubBg0TilemapResource6) == 0) r = 0;
        else MenuGraphics_UploadSubBgTilemap(gMenuGraphicsSharedSubBg0TilemapResource6, 0);
        if (MenuGraphics_FinishTilemapLoad(gMenuGraphicsSharedSubBg0TilemapResource) == 0) r = 0;
    } else {
        if (MenuGraphics_FinishTilemapLoad(gMenuGraphicsSharedSubBg0TilemapResource) == 0) r = 0;
        else MenuGraphics_UploadSubBgTilemap(gMenuGraphicsSharedSubBg0TilemapResource, 0);
    }
    if (MenuGraphics_FinishTilemapLoad(&gMenuGraphicsTilemapTemplateLoadState) != 0) {
        if (gMenuGraphicsTilemapTemplateLoadState.f18 != 0) {
            MI_CpuCopy8(gMenuGraphicsTilemapTemplateLoadState.f18, gMenuGraphicsUpperSubDisplayTextTilemapBackup, 0x180);
            MI_CpuCopy8(gMenuGraphicsTilemapTemplateLoadState.f18 + 0x1c0, gMenuGraphicsLowerSubDisplayTextTilemapBackup, 0x100);
            MenuGraphics_ReleaseSubBgTilemap(&gMenuGraphicsTilemapTemplateLoadState, 0, 0);
        }
    } else {
        r = 0;
    }
    if (MenuGraphics_FinishCharacterLoad(&gMenuGraphicsSubDigitCharacterResource) != 0) {
        if (gMenuGraphicsSubDigitCharacterResource.f1c == -1) {
            gMenuGraphicsSubDigitCharacterResource.f1c = SubBgChar_AllocTiles(1, 0x14);
            DC_FlushRange(gMenuGraphicsSubDigitCharacterResource.f18 + 0x2000, 0x280);
            GXS_LoadBG1Char(gMenuGraphicsSubDigitCharacterResource.f18 + 0x2000, gMenuGraphicsSubDigitCharacterResource.f1c << 5, 0x280);
            Mem_FreeThunk(gMenuGraphicsSubDigitCharacterResource.f18);
            gMenuGraphicsSubDigitCharacterResource.f18 = 0;
        }
    } else {
        r = 0;
    }
    if (gMenuGraphicsSubDisplayTransitionOffsetX.f14 != 0xc && gMenuGraphicsSubDisplayTransitionOffsetX.f14 != 0xd) {
        if (MenuGraphics_FinishResourceLoad(gMenuGraphicsSharedSubObjPaletteResource7) == 0) r = 0;
        else MenuGraphics_UploadSubObjPalette(gMenuGraphicsSharedSubObjPaletteResource7);
        if (MenuGraphics_FinishResourceLoad(gMenuGraphicsUnitStripObjPaletteResource) == 0) r = 0;
    } else {
        if (MenuGraphics_FinishResourceLoad(gMenuGraphicsUnitStripObjPaletteResource) == 0) r = 0;
        else MenuGraphics_UploadSubObjPalette(gMenuGraphicsUnitStripObjPaletteResource);
        if (gMenuGraphicsSubDisplayTransitionOffsetX.f14 == 0xc) {
            if (MenuGraphics_FinishResourceLoad(gMenuGraphicsSharedSubObjPaletteResource7) == 0) r = 0;
        }
    }
    if (gMenuGraphicsSubDisplayTransitionOffsetX.f14 != 0xc && gMenuGraphicsSubDisplayTransitionOffsetX.f14 != 0xd) {
        if (MenuGraphics_FinishSpriteLoad(gMenuGraphicsSharedSubObjResource8LoadPrefix) == 0) r = 0;
        else MenuGraphics_UploadSubObjTextures(gMenuGraphicsSharedSubObjResource8LoadPrefix);
        if (MenuGraphics_FinishSpriteLoad(gMenuGraphicsSharedSubObjResource5LoadPrefix) == 0) r = 0;
    } else {
        if (MenuGraphics_FinishSpriteLoad(gMenuGraphicsSharedSubObjResource5LoadPrefix) == 0) r = 0;
        else MenuGraphics_UploadSubObjTextures(gMenuGraphicsSharedSubObjResource5LoadPrefix);
        if (gMenuGraphicsSubDisplayTransitionOffsetX.f14 == 0xc) {
            if (MenuGraphics_FinishSpriteLoad(gMenuGraphicsSharedSubObjResource8LoadPrefix) == 0) r = 0;
        }
    }
    if (MenuGraphics_PollSubResourcePositionLoad() == 0) r = 0;
    return r;
}
