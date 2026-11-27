#include "types.h"

typedef struct {
    void *p0;
    void *p4;
    u32 lo : 19;
    u32 t : 3;
    u32 f22 : 1;
    u32 hi : 9;
    u8 padc[2];
    u16 h0c;
} ElHdr;

typedef struct {
    u8 pad0[8];
    u32 lo : 19;
    u32 kind : 3;
    u32 enabled : 1;
    u32 hi : 9;
    u16 x;
    u8 pade[0x13];
    u8 b21;
    s8 phaseStep;
    s8 phaseIndex;
} UiImageOffsetAccess;

typedef struct {
    u32 f0;
    UiImageOffsetAccess **elements;
    s32 elementCount;
} UiElementStorageAccess;

typedef struct { s8 limits[3]; } UiImagePhaseLimits;

extern const u8 gUiDigitFormatsAndImagePhaseLimits[];
extern const s16 gFxSinCosFirstQuadrantView[];
extern s32 UiElement_GetLayoutRelativeX(UiImageOffsetAccess *e);

#pragma opt_strength_reduction off

void UiElements_UpdateImageOffsets(UiElementStorageAccess *storage)
{
    UiImagePhaseLimits phaseLimits;
    UiImageOffsetAccess *image;
    s32 i;
    s32 v;
    s32 ang;
    s32 phaseLimit;
    s32 xOffset;

    phaseLimits = *(const UiImagePhaseLimits *)(gUiDigitFormatsAndImagePhaseLimits + 9);
    i = storage->elementCount - 1;
    goto cond;
body:
    image = storage->elements[i];
    if (image->enabled == 0) goto next;
    if (image->kind != 2) goto next;
    v = (u8)(image->b21 & 7);
    if (v == 0) goto next;
    if (v & 4) goto next;
    phaseLimit = phaseLimits.limits[image->phaseIndex];
    switch (image->phaseIndex) {
    case 0:
        ang = (u16)((image->phaseStep << 14) / phaseLimit);
        break;
    case 1:
        ang = (u16)(((phaseLimit - image->phaseStep) << 14) / phaseLimit);
        break;
    case 2:
        ang = 0;
        break;
    }
    xOffset = (gFxSinCosFirstQuadrantView[(ang >> 4) * 2] * 4) / 4096;
    if (v == 1) {
        xOffset = -xOffset;
    }
    image->x = xOffset + UiElement_GetLayoutRelativeX(image);
    image->phaseStep = image->phaseStep + 1;
    if (image->phaseStep >= phaseLimit) {
        image->phaseStep = 0;
        image->phaseIndex = image->phaseIndex + 1;
        if (image->phaseIndex == 3) {
            image->phaseIndex = 0;
        }
    }
next:
    i--;
cond:
    if (i >= 0) goto body;
}
