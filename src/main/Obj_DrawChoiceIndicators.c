#pragma opt_lifetimes off
#include "types.h"
extern u32 *Obj_GetChoiceIndicatorDrawInfo(void);
extern void TextObject_SetColorById(s32 textObjectId, s32 vertexColor);
extern void TextObject_SetAllGlyphPaletteOffsetsById(s32 textObjectId, s32 paletteOffset);
extern s32 TextObject_GetYById(s32 textObjectId);
extern s32 TextObject_GetXById(s32 textObjectId);

#define R(a) (*(vu32 *)(a))
static inline u32 PK(u32 textureVFx12, u32 textureUFx12){ s32 textureVFx4 = (s32)(textureVFx12 << 8) >> 16; s32 textureUFx4 = (s32)(textureUFx12 << 8) >> 16; return (u32)(u16)textureUFx4 | ((u32)(u16)textureVFx4 << 16); }

typedef struct { u32 choiceConfirmationDisabled : 1; } ChoiceIndicatorConfirmationFlagsView;
typedef struct {
    u8 n; u8 pad1; u8 sel; u8 pad3; u8 pad4[4];
    s16 h[4];
    u32 fl[1];
} L;

void Obj_DrawChoiceIndicators(u8 *choiceState, u32 depthOffset)
{
    s32 na;
    s32 textObjectId;
    s32 indicatorY;
    u8 choiceIndex;
    u32 *indicatorDrawInfo;
    u32 t0, t1, t2, t3;
    indicatorDrawInfo = Obj_GetChoiceIndicatorDrawInfo();
    choiceIndex = 0;
    goto c1;
b1:
    {
        if (((ChoiceIndicatorConfirmationFlagsView *)(choiceState + 0x10))[choiceIndex].choiceConfirmationDisabled == 1) {
            TextObject_SetColorById(((s16 *)(choiceState + 8))[choiceIndex], 0x4210);
            TextObject_SetAllGlyphPaletteOffsetsById(((s16 *)(choiceState + 8))[choiceIndex], 0);
        } else {
            TextObject_SetColorById(((s16 *)(choiceState + 8))[choiceIndex], 0x7fff);
            if (choiceIndex == choiceState[2]) TextObject_SetAllGlyphPaletteOffsetsById(((s16 *)(choiceState + 8))[choiceIndex], 9);
            else TextObject_SetAllGlyphPaletteOffsetsById(((s16 *)(choiceState + 8))[choiceIndex], 0);
        }
    }
    choiceIndex++;
c1:
    if (choiceIndex < choiceState[0]) goto b1;
    R(0x40004a8) = (indicatorDrawInfo[3] >> 3) | (indicatorDrawInfo[0] << 26) | (indicatorDrawInfo[1] << 20) | (indicatorDrawInfo[2] << 23) | 0x20000000;
    R(0x40004a4) = 0x1f00c0;
    R(0x40004ac) = indicatorDrawInfo[4] >> (4 - (indicatorDrawInfo[0] == 2));
    R(0x4000480) = 0x7fff;
    R(0x4000500) = 1;
    choiceIndex = 0;
    goto c2;
b2:
    {
        textObjectId = ((s16 *)(choiceState + 8))[choiceIndex];
        R(0x4000444) = 0;
        indicatorY = TextObject_GetYById(textObjectId) + 4;
        R(0x4000470) = TextObject_GetXById(textObjectId) - 0xc;
        R(0x4000470) = indicatorY;
        R(0x4000470) = -depthOffset;
        if (choiceIndex == choiceState[2]) {
            R(0x4000488) = PK(indicatorDrawInfo[0x44 / 4], indicatorDrawInfo[0x24 / 4]);
            R(0x400048c) = 0;
            R(0x400048c) = 0;
            R(0x4000488) = PK(indicatorDrawInfo[0x48 / 4], indicatorDrawInfo[0x28 / 4]);
            R(0x400048c) = 0x80000;
            R(0x400048c) = 0;
            R(0x4000488) = PK(indicatorDrawInfo[0x4c / 4], indicatorDrawInfo[0x2c / 4]);
            R(0x400048c) = 0x80008;
            R(0x400048c) = 0;
            R(0x4000488) = PK(indicatorDrawInfo[0x50 / 4], indicatorDrawInfo[0x30 / 4]);
            R(0x400048c) = 8;
            R(0x400048c) = 0;
        } else {
            R(0x4000488) = PK(indicatorDrawInfo[0x34 / 4], indicatorDrawInfo[0x14 / 4]);
            R(0x400048c) = 0;
            R(0x400048c) = 0;
            R(0x4000488) = PK(indicatorDrawInfo[0x38 / 4], indicatorDrawInfo[0x18 / 4]);
            R(0x400048c) = 0x80000;
            R(0x400048c) = 0;
            R(0x4000488) = PK(indicatorDrawInfo[0x3c / 4], indicatorDrawInfo[0x1c / 4]);
            R(0x400048c) = 0x80008;
            R(0x400048c) = 0;
            R(0x4000488) = PK(indicatorDrawInfo[0x40 / 4], indicatorDrawInfo[0x20 / 4]);
            R(0x400048c) = 8;
            R(0x400048c) = 0;
        }
        R(0x4000448) = 1;
    }
    choiceIndex++;
c2:
    if (choiceIndex < choiceState[0]) goto b2;
    R(0x4000504) = 0;
}
