#include "types.h"
typedef struct { u8 a, b; } Pr;
typedef struct { Pr p[10]; } MenuGraphicsSubSpriteYTableCopyView;
typedef struct { u32 pad0; u16 *animatedPaletteData; u8 pad8[0x2a]; u8 paletteCycleCount; u8 spriteAnimationCount; u32 animationUpdateCount; } MenuGraphicsSubPaletteSpriteControlPrefixView;
typedef struct { u32 paletteAnimationPosition; s8 paletteAnimationStep; } MenuGraphicsPaletteAnimationStateView;
typedef struct { u32 pad[3]; u8 *spriteGroups; } MenuGraphicsSubSpriteResourcePrefixView;
extern MenuGraphicsSubPaletteSpriteControlPrefixView gMenuGraphicsSubTilemapSceneControl;
extern MenuGraphicsPaletteAnimationStateView gMenuGraphicsSubPaletteAnimationStateStorage;
extern MenuGraphicsSubSpriteResourcePrefixView gMenuGraphicsSubTilemapSceneSpriteResource;
extern const MenuGraphicsSubSpriteYTableCopyView gMenuGraphicsAnimatedSubSpriteYPositions;
extern s32 MenuGraphics_GetSavedSubTilemapVariant(void);
extern s32 EventScript_GetSavedEventState(void);
extern void TransferQueue_Push(s32 operationId, s32 destination, void *sourceData, s32 byteCount);
extern s32 Graphics_IsScreenFadeComplete(s32 screenSelector);
extern void MenuGraphics_DrawSubSprites(s32 startOamIndex, void *spriteList, s32 xOffset, s32 yOffset, s32 priority, s32 f, s32 paletteOverride, s32 h);
extern void G2x_SetBlendAlpha_(u32 blendRegistersAddress, s32 firstTargetMask, s32 secondTargetMask, s32 coefficientA, s32 coefficientB);
void MenuGraphics_UpdateSubPaletteAndSpriteAnimation(void)
{
    s32 subTilemapVariant = MenuGraphics_GetSavedSubTilemapVariant();
    u16 *animatedPaletteData;
    u32 nextPaletteAnimationPosition;
    u32 paletteHalfwordOffset;
    u32 paletteCycleCount;
    u32 spriteAnimationCount;
    MenuGraphicsSubSpriteYTableCopyView spriteYPositions;
    if ((subTilemapVariant & 1) == 0 && subTilemapVariant != 4) return;
    if (subTilemapVariant == 4 && EventScript_GetSavedEventState() != 0x6e) return;
    animatedPaletteData = gMenuGraphicsSubTilemapSceneControl.animatedPaletteData;
    if (animatedPaletteData == 0) return;
    nextPaletteAnimationPosition = gMenuGraphicsSubPaletteAnimationStateStorage.paletteAnimationPosition + gMenuGraphicsSubPaletteAnimationStateStorage.paletteAnimationStep;
    gMenuGraphicsSubPaletteAnimationStateStorage.paletteAnimationPosition = nextPaletteAnimationPosition;
    if (subTilemapVariant == 3) {
        if (nextPaletteAnimationPosition == 0x20) {
            gMenuGraphicsSubPaletteAnimationStateStorage.paletteAnimationStep = -1;
            gMenuGraphicsSubPaletteAnimationStateStorage.paletteAnimationPosition = 0x1b;
        } else if (nextPaletteAnimationPosition == 0) {
            gMenuGraphicsSubPaletteAnimationStateStorage.paletteAnimationStep = 1;
            gMenuGraphicsSubPaletteAnimationStateStorage.paletteAnimationPosition = nextPaletteAnimationPosition + 1;
        }
        paletteHalfwordOffset = (gMenuGraphicsSubPaletteAnimationStateStorage.paletteAnimationPosition >> 2) << 4;
    } else {
        paletteCycleCount = gMenuGraphicsSubTilemapSceneControl.paletteCycleCount;
        if (paletteCycleCount < 3) {
            if (nextPaletteAnimationPosition == 0x18) {
                gMenuGraphicsSubPaletteAnimationStateStorage.paletteAnimationStep = -1;
                gMenuGraphicsSubPaletteAnimationStateStorage.paletteAnimationPosition = 0x14;
            } else if (nextPaletteAnimationPosition == 0) {
                gMenuGraphicsSubPaletteAnimationStateStorage.paletteAnimationStep = 1;
                gMenuGraphicsSubPaletteAnimationStateStorage.paletteAnimationPosition = 2;
                gMenuGraphicsSubTilemapSceneControl.paletteCycleCount = paletteCycleCount + 1;
            }
        } else if (nextPaletteAnimationPosition == 0x30) {
            gMenuGraphicsSubPaletteAnimationStateStorage.paletteAnimationPosition = nextPaletteAnimationPosition - 1;
        }
        paletteHalfwordOffset = (gMenuGraphicsSubPaletteAnimationStateStorage.paletteAnimationPosition / 3) << 4;
    }
    TransferQueue_Push(0x1f, 0x1e0, animatedPaletteData + paletteHalfwordOffset, 0x20);
    if (gMenuGraphicsSubTilemapSceneControl.animationUpdateCount++ <= 0x14) return;
    if (Graphics_IsScreenFadeComplete(2) == 0) return;
    spriteAnimationCount = gMenuGraphicsSubTilemapSceneControl.spriteAnimationCount;
    if (spriteAnimationCount >= 0x6e) return;
    if (subTilemapVariant == 3) return;
    spriteYPositions = gMenuGraphicsAnimatedSubSpriteYPositions;
    {
        s32 spriteOffsetX = 0x58;
        if ((u32)subTilemapVariant > 0x14) spriteOffsetX = 0xc8;
        MenuGraphics_DrawSubSprites(-1, gMenuGraphicsSubTilemapSceneSpriteResource.spriteGroups + (spriteAnimationCount / 2 + 5) * 8, spriteOffsetX, ((u8 *)&spriteYPositions)[(subTilemapVariant - 1) / 2], 0, 1, -1, 1);
    }
    gMenuGraphicsSubTilemapSceneControl.spriteAnimationCount++;
    G2x_SetBlendAlpha_(0x4001050, 0, 0x1f, 6, 8);
}
