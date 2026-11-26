#include "types.h"

typedef struct {
    u8 pad0[8];
    u32 lo : 22;
    u32 enabled : 1;
    u32 hi : 9;
    u8 padc[0x18];
} UiDigitImageAccess;



typedef struct { u8 format[4]; } UiSpacePaddedNumberFormat;
typedef struct { u8 format[5]; } UiZeroPaddedNumberFormat;
extern UiSpacePaddedNumberFormat gUiDigitFormatsAndImagePhaseLimits;

#pragma opt_strength_reduction off

extern void OS_SPrintf(char *out, char *fmt, s32 v);
extern void UiImage_SetTextureRectIndex(UiDigitImageAccess *o, u8 v);

void UiNumber_UpdateDigitImages(UiDigitImageAccess *images, s32 base, s32 fieldWidth, u32 flag, s32 val)
{
    UiSpacePaddedNumberFormat spaceFormat;
    UiZeroPaddedNumberFormat zeroFormat;
    char out[19];
    s32 powerOfTen;
    s32 i;

    spaceFormat = gUiDigitFormatsAndImagePhaseLimits;
    zeroFormat = *(UiZeroPaddedNumberFormat *)((u8 *)&gUiDigitFormatsAndImagePhaseLimits + 4);
    powerOfTen = 1;
    if (fieldWidth == 0) {
        return;
    }
    i = 0;
    goto c1;
l1:
    powerOfTen = powerOfTen * 10;
    i++;
c1:
    if (i < fieldWidth) goto l1;
    if (val < 0) {
        return;
    }
    if (val > powerOfTen - 1) {
        val = powerOfTen - 1;
    }
    if (val >= 0x5f5e0ff) {
        val = 0x5f5e0ff;
    }
    if (flag & 1) {
        zeroFormat.format[2] = fieldWidth + 0x30;
        OS_SPrintf(out, (char *)&zeroFormat, val);
    } else {
        spaceFormat.format[1] = fieldWidth + 0x30;
        OS_SPrintf(out, (char *)&spaceFormat, val);
    }
    i = 0;
    goto c2;
l2:
    {
        s32 character = out[i];
        if (character == 0x20) {
            images->enabled = 0;
        } else {
            UiImage_SetTextureRectIndex(images, base + character - 0x30);
            images->enabled = 1;
        }
        images++;
        i++;
    }
c2:
    if (i < fieldWidth) goto l2;
}
