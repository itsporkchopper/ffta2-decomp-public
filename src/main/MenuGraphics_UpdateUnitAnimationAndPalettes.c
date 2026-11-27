#include "types.h"
typedef struct { u32 resourceLoadState; void *unit; u8 alternateImageFrames[0x500]; u32 fileHandle; u32 readByteCount; u32 readBuffer; u32 animationStepCounter; u8 animationStepIndex; u8 cachedAnimationStepIndex; u8 pad[6]; } MenuGraphicsUnitAnimationSlotView;
typedef struct {
    u8 baseImage[0x280]; u8 sourcePalette[0x20]; u8 stagedPalette[0x20]; u8 effectPalette[0x20]; void *key; u8 pad[0x0c]; u8 cachedPaletteEffectMode; u8 cachedPaletteIntensity; u8 pad2[2];
} MenuGraphicsUnitImagePaletteEntryView;
typedef struct { u8 p0[0x90]; MenuGraphicsUnitImagePaletteEntryView unitResourceEntries[0x18]; } MenuGraphicsUnitPaletteResourceStateView;
typedef struct { u32 id; void *key; u32 imageTransferByteOffset; u32 paletteTransferByteOffset; } MenuGraphicsUnitTransferSlotView;
extern u8 *gMenuGraphicsUnitResourceState;
typedef struct { u8 pad[0x14]; s32 subDisplayState; } MenuGraphicsSubDisplayStatePrefixView;
extern MenuGraphicsSubDisplayStatePrefixView gMenuGraphicsSubDisplayTransitionOffsetX;
extern u8 gMenuGraphicsUnitAnimationPhaseTransferSelectors[];
extern void *MenuGraphics_GetSelectedUnit(void);
extern void *MenuGraphics_FindUnitTransferSlot(void *k);
extern void *MenuGraphics_AcquireUnitResourceSlot(void);
extern s32 Unit_TestFlagSafe(void *o, u32 b);
extern void MenuGraphics_QueueUnitResourceTransfers(void *p);
extern void TransferQueue_Push(s32 a, u32 b, void *c, u32 d);
extern u32 MenuGraphics_BeginUnitResourceRead(void *k, void *a, void *b, u32 c);
extern s32 MenuGraphics_PollUnitResourceRead(void *h, u32 a, u32 b, u32 c);
extern void MenuGraphics_CopyUnitImageFromReadBuffer(void *a, void *b, u32 c, u32 d);
extern s32 UnitActor_GetPaletteEffectModeAndPreviewIntensityByUnit(void *k, u8 *out);
extern void MI_CpuCopy8(void *d, void *s, u32 n);
extern void Palette_Desaturate(void *a, void *b, u32 c, u32 d);
extern void Palette_TintByGrayLevelToRgb31G10B0(void *a, void *b, u32 c, u32 d);
extern void Palette_TintByGrayLevelToRgb20G31B10(void *a, void *b, u32 c, u32 d);
extern void Palette_TintByGrayLevelToRgb20G10B31(void *a, void *b, u32 c, u32 d);
extern void Palette_TintByGrayLevelToRgb31G20B10(void *a, void *b, u32 c, u32 d);
extern s32 ItemData_IsWeapon(void *k);
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_loop_invariants off
void MenuGraphics_UpdateUnitAnimationAndPalettes(void)
{
    s32 resourceSlotIndex;
    MenuGraphicsUnitAnimationSlotView *animationSlot;
    void *key;
    u8 *resourceStateBase;
    s32 paletteEffectMode;
    MenuGraphicsUnitTransferSlotView *transferSlot;
    MenuGraphicsUnitImagePaletteEntryView *paletteResourceEntry;
    u8 paletteIntensity;
    resourceStateBase = gMenuGraphicsUnitResourceState;
    animationSlot = (MenuGraphicsUnitAnimationSlotView *)(resourceStateBase + 0x4778) + *(u8 *)(resourceStateBase + 0x4770);
    key = MenuGraphics_GetSelectedUnit();
    if (gMenuGraphicsUnitResourceState == 0 || gMenuGraphicsSubDisplayTransitionOffsetX.subDisplayState == 10 || animationSlot == 0) return;
    if (animationSlot->unit == key) {
        switch (animationSlot->resourceLoadState) {
        case 1:
            animationSlot->readBuffer = MenuGraphics_BeginUnitResourceRead(animationSlot->unit, &animationSlot->fileHandle, &animationSlot->readByteCount, 0);
            animationSlot->resourceLoadState = 2;
            break;
        case 2:
            if (MenuGraphics_PollUnitResourceRead(&animationSlot->fileHandle, 0, 0, animationSlot->readBuffer) != 0) {
                MenuGraphics_CopyUnitImageFromReadBuffer(animationSlot->alternateImageFrames, &animationSlot->readBuffer, 1, 0);
                MenuGraphics_CopyUnitImageFromReadBuffer(animationSlot->alternateImageFrames + 0x280, &animationSlot->readBuffer, 2, 1);
                animationSlot->resourceLoadState = 3;
            }
            break;
        case 3:
            {
                MenuGraphicsUnitTransferSlotView *selectedUnitTransferSlot;
                u32 animationStepThreshold;
                selectedUnitTransferSlot = MenuGraphics_FindUnitTransferSlot(key);
                animationStepThreshold = 0xc;
                if (selectedUnitTransferSlot == 0) break;
                if (Unit_TestFlagSafe(key, 0x16) != 0) animationStepThreshold >>= 1;
                else if (Unit_TestFlagSafe(key, 0x17) != 0) animationStepThreshold <<= 1;
                if (*(s32 *)(gMenuGraphicsUnitResourceState + 0x56d8) != 0) {
                    animationSlot->animationStepCounter++;
                    if (animationSlot->animationStepCounter > animationStepThreshold) {
                        animationSlot->animationStepCounter = 0;
                        animationSlot->animationStepIndex++;
                        if (animationSlot->animationStepIndex == 4) animationSlot->animationStepIndex = 0;
                    }
                }
                if (Unit_TestFlagSafe(key, 0x18) != 0 || Unit_TestFlagSafe(key, 3) != 0 || Unit_TestFlagSafe(key, 9) != 0) {
                    animationSlot->animationStepIndex = 0;
                    animationSlot->animationStepCounter = 0;
                }
                if (animationSlot->animationStepIndex != animationSlot->cachedAnimationStepIndex) {
                    u32 imageSelector = gMenuGraphicsUnitAnimationPhaseTransferSelectors[animationSlot->animationStepIndex];
                    if (imageSelector == 0) MenuGraphics_QueueUnitResourceTransfers(selectedUnitTransferSlot);
                    else TransferQueue_Push(0x23, selectedUnitTransferSlot->imageTransferByteOffset, animationSlot->alternateImageFrames + (imageSelector - 1) * 0x280, 0x280);
                    animationSlot->cachedAnimationStepIndex = animationSlot->animationStepIndex;
                }
            }
            break;
        }
    } else {
        void *acquiredAnimationSlot = MenuGraphics_AcquireUnitResourceSlot();
        resourceSlotIndex = 0;
        goto c0;
b0:
        if (acquiredAnimationSlot == (void *)((MenuGraphicsUnitAnimationSlotView *)(gMenuGraphicsUnitResourceState + 0x4778) + resourceSlotIndex)) {
            *(u8 *)(gMenuGraphicsUnitResourceState + 0x4770) = resourceSlotIndex;
            goto done;
        }
        resourceSlotIndex++;
c0:
        if (resourceSlotIndex < 3) goto b0;
done:
        ;
    }
    resourceSlotIndex = 0;
    goto c1;
b1:
    {
        paletteResourceEntry = &((MenuGraphicsUnitPaletteResourceStateView *)gMenuGraphicsUnitResourceState)->unitResourceEntries[resourceSlotIndex];
        if (paletteResourceEntry->key == 0) goto nx;
        transferSlot = MenuGraphics_FindUnitTransferSlot(paletteResourceEntry->key);
        if (transferSlot == 0 || transferSlot->paletteTransferByteOffset == 0) goto nx;
        paletteEffectMode = UnitActor_GetPaletteEffectModeAndPreviewIntensityByUnit(paletteResourceEntry->key, &paletteIntensity) & 0xff;
        if (paletteEffectMode != paletteResourceEntry->cachedPaletteEffectMode) {
            paletteResourceEntry->cachedPaletteIntensity = paletteIntensity;
            if (paletteIntensity == 0 || paletteEffectMode == 0) {
                MI_CpuCopy8(paletteResourceEntry->sourcePalette, paletteResourceEntry->stagedPalette, 0x20);
            } else {
                paletteResourceEntry->cachedPaletteEffectMode = paletteEffectMode;
                switch (paletteEffectMode & 0xff) {
                case 1:
                    Palette_Desaturate(paletteResourceEntry->effectPalette, paletteResourceEntry->sourcePalette, paletteIntensity, 0x10);
                    MI_CpuCopy8(paletteResourceEntry->effectPalette, paletteResourceEntry->stagedPalette, 0x20);
                    break;
                case 2:
                    Palette_TintByGrayLevelToRgb31G10B0(paletteResourceEntry->effectPalette, paletteResourceEntry->sourcePalette, paletteIntensity, 0x10);
                    MI_CpuCopy8(paletteResourceEntry->effectPalette, paletteResourceEntry->stagedPalette, 0x20);
                    break;
                case 3:
                    Palette_TintByGrayLevelToRgb20G31B10(paletteResourceEntry->effectPalette, paletteResourceEntry->sourcePalette, paletteIntensity, 0x10);
                    MI_CpuCopy8(paletteResourceEntry->effectPalette, paletteResourceEntry->stagedPalette, 0x20);
                    break;
                case 4:
                    Palette_TintByGrayLevelToRgb20G10B31(paletteResourceEntry->effectPalette, paletteResourceEntry->sourcePalette, paletteIntensity, 0x10);
                    MI_CpuCopy8(paletteResourceEntry->effectPalette, paletteResourceEntry->stagedPalette, 0x20);
                    break;
                case 5:
                    Palette_TintByGrayLevelToRgb31G20B10(paletteResourceEntry->effectPalette, paletteResourceEntry->sourcePalette, paletteIntensity, 0x10);
                    MI_CpuCopy8(paletteResourceEntry->effectPalette, paletteResourceEntry->stagedPalette, 0x20);
                    break;
                }
            }
        } else {
            if (paletteIntensity == paletteResourceEntry->cachedPaletteIntensity || paletteEffectMode == 0) goto nx;
            paletteResourceEntry->cachedPaletteIntensity = paletteIntensity;
            if (paletteIntensity == 0) MI_CpuCopy8(paletteResourceEntry->sourcePalette, paletteResourceEntry->stagedPalette, 0x20);
            else MI_CpuCopy8(paletteResourceEntry->effectPalette, paletteResourceEntry->stagedPalette, 0x20);
        }
        TransferQueue_Push(0x1e, transferSlot->paletteTransferByteOffset, paletteResourceEntry->stagedPalette, 0x20);
    }
nx:
    resourceSlotIndex++;
c1:
    if (resourceSlotIndex < 0x18) goto b1;
}
