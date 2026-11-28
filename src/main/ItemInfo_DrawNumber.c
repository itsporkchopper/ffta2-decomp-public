#include "types.h"
#pragma opt_loop_invariants off

typedef struct { u8 pad[0xc]; u32 spriteLists; } SpriteListPointerAccess;
extern SpriteListPointerAccess gItemInfoSpriteLoad;

extern void MenuGraphics_DrawSubSprites(s32 startOamIndex, u32 spriteListAddress, s32 xTranslation, u32 yTranslation, u32 priority, u32 f, u32 paletteOverride, u32 h);
extern u64 _u32_div_f(u32 numerator, u32 denominator);

void ItemInfo_DrawNumber(u32 signedMode, s16 value, u32 maxDigits, s32 rightX, u32 y, s32 digitSpacing, u32 showLeadingZeros, u32 glyphBankSelector, u32 paletteOverride, u32 priority, u32 useOverflowGlyphs)
{
    u32 glyphBaseIndex;
    u8 digitIndex;
    u8 powerIndex;
    u32 decimalPower;
    u32 digit;
    u64 quotient_remainder;

    if (signedMode != 0 && value == 0) return;
    if (glyphBankSelector != 0) glyphBaseIndex = 4;
    else glyphBaseIndex = 0xe;
    if (signedMode != 0 && value > 0) {
        paletteOverride = 5;
    } else if (signedMode != 0 && value < 0) {
        value *= -1;
        paletteOverride = 6;
    }
    if (value > 0x3e7) {
        if (useOverflowGlyphs != 0) {
            digitIndex = 0;
            value = 0;
            goto c1;
b1:
            MenuGraphics_DrawSubSprites(-1, gItemInfoSpriteLoad.spriteLists + 0x1e8, (s16)(rightX - digitSpacing * (u32)digitIndex), y, priority, 0, paletteOverride, 0);
            digitIndex = (u8)(digitIndex + 1);
c1:
            if (digitIndex < maxDigits) goto b1;
            return;
        }
        value = 0x3e7;
    }
    digitIndex = 0;
    goto c2;
b2:
    decimalPower = 10;
    powerIndex = 0;
    goto c3;
b3:
    decimalPower = decimalPower * 10;
    powerIndex = (u8)(powerIndex + 1);
c3:
    if (powerIndex < digitIndex) goto b3;
    if ((u32)value >= decimalPower / 10 || showLeadingZeros != 0 || (digitIndex == 0 && value == 0)) {
        quotient_remainder = _u32_div_f((u32)value, decimalPower);
        digit = (u32)_u32_div_f((u32)(quotient_remainder >> 32) * 10, decimalPower);
        MenuGraphics_DrawSubSprites(-1, gItemInfoSpriteLoad.spriteLists + (glyphBaseIndex + digit) * 8, (s16)(rightX - digitSpacing * (u32)digitIndex), y, priority, 0, paletteOverride, 0);
    } else if (signedMode != 0 && paletteOverride == 5) {
        MenuGraphics_DrawSubSprites(-1, gItemInfoSpriteLoad.spriteLists + 0xc0, (s16)(rightX - digitSpacing * (u32)digitIndex), y, priority, 0, paletteOverride, 0);
        return;
    } else {
        if (signedMode == 0) return;
        if (paletteOverride != 6) return;
        MenuGraphics_DrawSubSprites(-1, gItemInfoSpriteLoad.spriteLists + 0xc8, (s16)(rightX - digitSpacing * (u32)digitIndex), y, priority, 0, paletteOverride, 0);
        return;
    }
    digitIndex = (u8)(digitIndex + 1);
c2:
    if (digitIndex < maxDigits) goto b2;
}
