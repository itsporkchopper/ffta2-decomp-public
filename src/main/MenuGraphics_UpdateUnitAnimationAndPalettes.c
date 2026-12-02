#include "menu_graphics_unit_resource_io.h"
#include "menu_graphics_unit_resource.h"


typedef struct { u8 pad[0x14]; s32 subDisplayState; } MenuGraphicsSubDisplayStatePrefixView;
extern MenuGraphicsSubDisplayStatePrefixView gMenuGraphicsSubDisplayTransitionOffsetX;
extern u8 gMenuGraphicsUnitAnimationPhaseTransferSelectors[];
extern s32 MenuGraphics_GetSelectedUnit(void);
extern MenuGraphicsUnitTransferSlot *MenuGraphics_FindUnitTransferSlot(void *unit);
extern MenuGraphicsUnitAnimationSlot *MenuGraphics_AcquireUnitResourceSlot(u32 key);
extern s32 Unit_TestFlagSafe(void *unit, u32 flagIndex);
extern void MenuGraphics_QueueUnitResourceTransfers(MenuGraphicsUnitTransferSlot *transferSlot);
extern void TransferQueue_Push(s32 transferKind, u32 destination, void *sourceBuffer, u32 byteCount);
extern s32 UnitActor_GetPaletteEffectModeAndPreviewIntensityByUnit(void *unit, u8 *previewIntensityOut);
extern void MI_CpuCopy8(void *source, void *destination, u32 byteCount);
extern void Palette_Desaturate(void *dst, void *src, u32 strength, u32 n);
extern void Palette_TintByGrayLevelToRgb31G10B0(void *dst, void *src, u32 strength, u32 n);
extern void Palette_TintByGrayLevelToRgb20G31B10(void *dst, void *src, u32 strength, u32 n);
extern void Palette_TintByGrayLevelToRgb20G10B31(void *dst, void *src, u32 strength, u32 n);
extern void Palette_TintByGrayLevelToRgb31G20B10(void *dst, void *src, u32 strength, u32 n);
extern s32 ItemData_IsWeapon(void *k);
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_loop_invariants off
void MenuGraphics_UpdateUnitAnimationAndPalettes(void)
{
    s32 resourceSlotIndex;
    MenuGraphicsUnitAnimationSlot *animationSlot;
    void *key;
    MenuGraphicsUnitResourceState *resourceStateBase;
    s32 paletteEffectMode;
    MenuGraphicsUnitTransferSlot *transferSlot;
    MenuGraphicsUnitResourceEntry *paletteResourceEntry;
    u8 paletteIntensity;
    resourceStateBase = gMenuGraphicsUnitResourceState;
    animationSlot = &resourceStateBase->animationSlots[resourceStateBase->animationSlotIndex];
    key = (void *)MenuGraphics_GetSelectedUnit();
    if (gMenuGraphicsUnitResourceState == 0 || gMenuGraphicsSubDisplayTransitionOffsetX.subDisplayState == 10 || animationSlot == 0) return;
    if (animationSlot->unitKey == key) {
        switch (animationSlot->resourceLoadState) {
        case 1:
            animationSlot->readBuffer = MenuGraphics_BeginUnitResourceRead(animationSlot->unitKey, &animationSlot->fileEntry, &animationSlot->readByteCount, 0);
            animationSlot->resourceLoadState = 2;
            break;
        case 2:
            if (MenuGraphics_PollUnitResourceRead(&animationSlot->fileEntry, 0, 0, animationSlot->readBuffer) != 0) {
                MenuGraphics_CopyUnitImageFromReadBuffer(animationSlot->alternateImageFrames, &animationSlot->readBuffer, 1, 0);
                MenuGraphics_CopyUnitImageFromReadBuffer(animationSlot->alternateImageFrames + 0x280, &animationSlot->readBuffer, 2, 1);
                animationSlot->resourceLoadState = 3;
            }
            break;
        case 3:
            {
                MenuGraphicsUnitTransferSlot *selectedUnitTransferSlot;
                u32 animationStepThreshold;
                selectedUnitTransferSlot = MenuGraphics_FindUnitTransferSlot(key);
                animationStepThreshold = 0xc;
                if (selectedUnitTransferSlot == 0) break;
                if (Unit_TestFlagSafe(key, 0x16) != 0) animationStepThreshold >>= 1;
                else if (Unit_TestFlagSafe(key, 0x17) != 0) animationStepThreshold <<= 1;
                if (gMenuGraphicsUnitResourceState->animationAdvanceEnabled != 0) {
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
        MenuGraphicsUnitAnimationSlot *acquiredAnimationSlot = MenuGraphics_AcquireUnitResourceSlot((u32)key);
        resourceSlotIndex = 0;
        goto c0;
b0:
        if (acquiredAnimationSlot == &gMenuGraphicsUnitResourceState->animationSlots[resourceSlotIndex]) {
            gMenuGraphicsUnitResourceState->animationSlotIndex = resourceSlotIndex;
            goto done;
        }
        resourceSlotIndex++;
c0:
        if (resourceSlotIndex < MENU_GRAPHICS_UNIT_ANIMATION_SLOT_COUNT) goto b0;
done:
        ;
    }
    resourceSlotIndex = 0;
    goto c1;
b1:
    {
        paletteResourceEntry = &gMenuGraphicsUnitResourceState->resources.unitResourceEntries[resourceSlotIndex];
        if (paletteResourceEntry->unitKey == 0) goto nx;
        transferSlot = MenuGraphics_FindUnitTransferSlot(paletteResourceEntry->unitKey);
        if (transferSlot == 0 || transferSlot->paletteTransferByteOffset == 0) goto nx;
        paletteEffectMode = UnitActor_GetPaletteEffectModeAndPreviewIntensityByUnit(paletteResourceEntry->unitKey, &paletteIntensity) & 0xff;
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
