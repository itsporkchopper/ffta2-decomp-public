#include "types.h"
typedef struct { u32 pad0; u32 f4; u32 f8; u32 fc; u32 f10; } G;
typedef struct { u8 pad[0xc]; void (*wait)(s32); } W;
extern G gMenuGraphicsSubTilemapSceneControl;
extern u8 gMenuGraphicsSubBg0TilemapLoadPrefix[], gMenuGraphicsSubBg0TilemapScreenOffset[], gMenuGraphicsSubBg0TilemapHeapAndFlags[], gMenuGraphicsSubTilemapSceneBg1TilemapResource[], gMenuGraphicsSubTilemapSceneBg2TilemapResource[], gMenuGraphicsSubTilemapSceneBg3TilemapResource[];
extern u8 gMenuGraphicsSubTilemapSceneObjPaletteResource[], gMenuGraphicsSubTilemapSceneSpriteResource[], gMenuGraphicsSubTilemapSceneBg2CharacterResource[], gMenuGraphicsSubTilemapSceneBg0CharacterResource[], gMenuGraphicsSubTilemapSceneAnimatedPaletteResource[], data_021323d8[];
extern u8 gMenuGraphicsSubBgPaletteCycleColors[], gMenuGraphicsSubBgPaletteCycleRepeatColors[];
#define I(sym, off) (*(s32 *)((sym) + (off)))
#define U(sym, off) (*(u8 **)((sym) + (off)))
extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern void MI_CpuCopy8(void *d, void *s, s32 n);
extern void Bg_ConfigureSubLayout(s32 a);
extern void MenuGraphics_ResetSubDisplay(void);
extern void MenuGraphics_BeginResourceLoad(void *o, s32 id, s32 n);
extern s32 MenuGraphics_GetSavedSubTilemapVariant(void);
extern s32 SaveData_GetFlaggedEntryCount(void);
extern s32 MenuGraphics_FinishResourceLoad(void *o);
extern s32 MenuGraphics_FinishCharacterLoad(void *o);
extern s32 MenuGraphics_FinishTilemapLoad(void *o);
extern s32 MenuGraphics_FinishSpriteLoad(void *o);
extern void MenuGraphics_UpdateSubTilemapSectionMasks(void);
extern void MenuGraphics_UploadSubBgPalette(void *o);
extern void *Mem_AllocSigned(s32 a, s32 b);
extern void MenuGraphics_ReleaseSubBgPalette(void *o, s32 a);
extern void DC_FlushRange(s32 a, s32 b);
extern void GXS_LoadBG0Char(s32 a, s32 b, s32 c);
extern void GXS_LoadBG2Char(s32 a, s32 b, s32 c);
extern void Mem_FreeThunk(s32 a);
extern void MenuGraphics_UploadSubBgTilemap(void *o, s32 a);
extern void MenuGraphics_UploadSubObjPalette(void *o);
extern void MenuGraphics_UploadSubObjTextures(void *o);
extern void SubOam_ClearRange(s32 a, s32 b);
extern void MenuGraphics_UpdateSubPaletteAndSpriteAnimation(void);
extern void MenuGraphics_UpdateSubBgPaletteCycle(void);
extern void MenuGraphics_DrawSubSprites(s32 a, u8 *b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h);
extern void MenuGraphics_QueueSubOam(void);
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_loop_invariants off
void MenuGraphics_RunSubTilemapSceneTask(W *w)
{
    s32 i;
    s32 off;
    s32 t;
    s32 n;
    s32 m;
    s32 r9;
    s32 neg;
    s32 one;
    if (gMenuGraphicsSubTilemapSceneControl.fc != 0) return;
    gMenuGraphicsSubTilemapSceneControl.fc = 1;
    gMenuGraphicsSubTilemapSceneControl.f8 = 0;
    w->wait(2);
    gMenuGraphicsSubTilemapSceneControl.f10 = 0;
    Bg_ConfigureSubLayout(1);
    MenuGraphics_ResetSubDisplay();
    MI_CpuFill8(data_021323d8, 0, 0x24);
    I(data_021323d8, 0x18) = -1;
    I(data_021323d8, 0x1c) = 5;
    MI_CpuFill8(gMenuGraphicsSubTilemapSceneAnimatedPaletteResource, 0, 0x24);
    I(gMenuGraphicsSubTilemapSceneAnimatedPaletteResource, 0x18) = -1;
    I(gMenuGraphicsSubTilemapSceneAnimatedPaletteResource, 0x1c) = 5;
    MI_CpuFill8(gMenuGraphicsSubTilemapSceneBg0CharacterResource, 0, 0x24);
    I(gMenuGraphicsSubTilemapSceneBg0CharacterResource, 0x1c) = -1;
    MI_CpuFill8(gMenuGraphicsSubTilemapSceneBg2CharacterResource, 0, 0x24);
    I(gMenuGraphicsSubTilemapSceneBg2CharacterResource, 0x1c) = -1;
    i = 0;
    goto c1;
b1:
    off = i * 0x28;
    MI_CpuFill8(gMenuGraphicsSubBg0TilemapLoadPrefix + off, 0, 0x28);
    I(gMenuGraphicsSubBg0TilemapScreenOffset, off) = -1;
    I(gMenuGraphicsSubBg0TilemapHeapAndFlags, off) = 5;
    i++;
c1:
    if (i < 4) goto b1;
    MI_CpuFill8(gMenuGraphicsSubTilemapSceneObjPaletteResource, 0, 0x24);
    I(gMenuGraphicsSubTilemapSceneObjPaletteResource, 0x18) = -1;
    I(gMenuGraphicsSubTilemapSceneObjPaletteResource, 0x1c) = 5;
    MI_CpuFill8(gMenuGraphicsSubTilemapSceneSpriteResource, 0, 0x28);
    I(gMenuGraphicsSubTilemapSceneSpriteResource, 0x1c) = -1;
    I(gMenuGraphicsSubTilemapSceneSpriteResource, 0x20) = 5;
    MenuGraphics_BeginResourceLoad(data_021323d8, 0x11, 2);
    MenuGraphics_BeginResourceLoad(gMenuGraphicsSubTilemapSceneAnimatedPaletteResource, 0x12, 2);
    MenuGraphics_BeginResourceLoad(gMenuGraphicsSubTilemapSceneBg0CharacterResource, 0x13, 2);
    MenuGraphics_BeginResourceLoad(gMenuGraphicsSubTilemapSceneBg2CharacterResource, 0x14, 2);
    if (MenuGraphics_GetSavedSubTilemapVariant() == 0) {
        MenuGraphics_BeginResourceLoad(gMenuGraphicsSubBg0TilemapLoadPrefix, 0x15, 2);
        *(vu32 *)0x4001000 = (*(vu32 *)0x4001000 & ~0x1f00) | 0x100;
    } else {
        MenuGraphics_BeginResourceLoad(gMenuGraphicsSubBg0TilemapLoadPrefix, 0x16, 2);
        *(vu32 *)0x4001000 = (*(vu32 *)0x4001000 & ~0x1f00) | 0x1f00;
    }
    m = SaveData_GetFlaggedEntryCount();
    if ((u32)m >= 0x12c) {
        r9 = 9;
    } else {
        r9 = (u8)((m % 50) / 5);
    }
    if (r9 != 0) MenuGraphics_BeginResourceLoad(gMenuGraphicsSubTilemapSceneBg1TilemapResource, r9 + 0x16, 2);
    MenuGraphics_BeginResourceLoad(gMenuGraphicsSubTilemapSceneBg2TilemapResource, 0x21, 2);
    MenuGraphics_BeginResourceLoad(gMenuGraphicsSubTilemapSceneBg3TilemapResource, 0x22, 2);
    MenuGraphics_BeginResourceLoad(gMenuGraphicsSubTilemapSceneObjPaletteResource, 0x23, 2);
    MenuGraphics_BeginResourceLoad(gMenuGraphicsSubTilemapSceneSpriteResource, 0x24, 2);
top:
    if (MenuGraphics_FinishResourceLoad(data_021323d8) == 0
        || MenuGraphics_FinishResourceLoad(gMenuGraphicsSubTilemapSceneAnimatedPaletteResource) == 0
        || MenuGraphics_FinishCharacterLoad(gMenuGraphicsSubTilemapSceneBg0CharacterResource) == 0
        || MenuGraphics_FinishCharacterLoad(gMenuGraphicsSubTilemapSceneBg2CharacterResource) == 0
        || MenuGraphics_FinishTilemapLoad(gMenuGraphicsSubBg0TilemapLoadPrefix) == 0
        || MenuGraphics_FinishTilemapLoad(gMenuGraphicsSubTilemapSceneBg1TilemapResource) == 0
        || MenuGraphics_FinishTilemapLoad(gMenuGraphicsSubTilemapSceneBg2TilemapResource) == 0
        || MenuGraphics_FinishTilemapLoad(gMenuGraphicsSubTilemapSceneBg3TilemapResource) == 0
        || MenuGraphics_FinishResourceLoad(gMenuGraphicsSubTilemapSceneObjPaletteResource) == 0
        || MenuGraphics_FinishSpriteLoad(gMenuGraphicsSubTilemapSceneSpriteResource) == 0) {
        w->wait(1);
        goto top;
    }
    MenuGraphics_UpdateSubTilemapSectionMasks();
    MI_CpuCopy8(U(data_021323d8, 0x14) + 0x1a2, gMenuGraphicsSubBgPaletteCycleColors, 0x1e);
    MI_CpuCopy8(U(data_021323d8, 0x14) + 0x1a2, gMenuGraphicsSubBgPaletteCycleRepeatColors, 0x1e);
    MenuGraphics_UploadSubBgPalette(data_021323d8);
    gMenuGraphicsSubTilemapSceneControl.f4 = (u32)Mem_AllocSigned(3, I(gMenuGraphicsSubTilemapSceneAnimatedPaletteResource, 0x10));
    MI_CpuCopy8(U(gMenuGraphicsSubTilemapSceneAnimatedPaletteResource, 0x14), (void *)gMenuGraphicsSubTilemapSceneControl.f4, I(gMenuGraphicsSubTilemapSceneAnimatedPaletteResource, 0x10));
    MenuGraphics_ReleaseSubBgPalette(gMenuGraphicsSubTilemapSceneAnimatedPaletteResource, 0);
    DC_FlushRange(I(gMenuGraphicsSubTilemapSceneBg0CharacterResource, 0x18), I(gMenuGraphicsSubTilemapSceneBg0CharacterResource, 0x14));
    GXS_LoadBG0Char(I(gMenuGraphicsSubTilemapSceneBg0CharacterResource, 0x18), 0, I(gMenuGraphicsSubTilemapSceneBg0CharacterResource, 0x14));
    Mem_FreeThunk(I(gMenuGraphicsSubTilemapSceneBg0CharacterResource, 0x18));
    I(gMenuGraphicsSubTilemapSceneBg0CharacterResource, 0x18) = 0;
    DC_FlushRange(I(gMenuGraphicsSubTilemapSceneBg2CharacterResource, 0x18), I(gMenuGraphicsSubTilemapSceneBg2CharacterResource, 0x14));
    GXS_LoadBG2Char(I(gMenuGraphicsSubTilemapSceneBg2CharacterResource, 0x18), 0, I(gMenuGraphicsSubTilemapSceneBg2CharacterResource, 0x14));
    Mem_FreeThunk(I(gMenuGraphicsSubTilemapSceneBg2CharacterResource, 0x18));
    I(gMenuGraphicsSubTilemapSceneBg2CharacterResource, 0x18) = 0;
    MenuGraphics_UploadSubBgTilemap(gMenuGraphicsSubBg0TilemapLoadPrefix, 0);
    if (r9 != 0) MenuGraphics_UploadSubBgTilemap(gMenuGraphicsSubTilemapSceneBg1TilemapResource, 1);
    MenuGraphics_UploadSubBgTilemap(gMenuGraphicsSubTilemapSceneBg2TilemapResource, 2);
    MenuGraphics_UploadSubBgTilemap(gMenuGraphicsSubTilemapSceneBg3TilemapResource, 3);
    MenuGraphics_UploadSubObjPalette(gMenuGraphicsSubTilemapSceneObjPaletteResource);
    MenuGraphics_UploadSubObjTextures(gMenuGraphicsSubTilemapSceneSpriteResource);
    gMenuGraphicsSubTilemapSceneControl.f8 = 1;
    neg = -1;
    one = 1;
    goto c2;
b2:
    SubOam_ClearRange(0, neg);
    MenuGraphics_UpdateSubPaletteAndSpriteAnimation();
    MenuGraphics_UpdateSubBgPaletteCycle();
    n = (u8)(m / 50);
    if ((u32)n > 5) n = 5;
    if (n != 0) MenuGraphics_DrawSubSprites(neg, U(gMenuGraphicsSubTilemapSceneSpriteResource, 0xc) + (n - 1) * 8, 0x80, 0x60, 0, one, neg, 0);
    MenuGraphics_QueueSubOam();
    w->wait(1);
c2:
    if (gMenuGraphicsSubTilemapSceneControl.f10 == 0) goto b2;
}
