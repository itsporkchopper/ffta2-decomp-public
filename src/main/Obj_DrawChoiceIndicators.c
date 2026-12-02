#pragma opt_lifetimes off
#include "obj_window.h"
extern ObjChoiceIndicatorDrawInfo *Obj_GetChoiceIndicatorDrawInfo(void);
extern void TextObject_SetColorById(s32 textObjectId, s32 vertexColor);
extern void TextObject_SetAllGlyphPaletteOffsetsById(s32 textObjectId, s32 paletteOffset);
extern s32 TextObject_GetYById(s32 textObjectId);
extern s32 TextObject_GetXById(s32 textObjectId);

#define REG(a) (*(vu32 *)(a))
static inline u32 PK(u32 textureVFx12, u32 textureUFx12){ s32 textureVFx4 = (s32)(textureVFx12 << 8) >> 16; s32 textureUFx4 = (s32)(textureUFx12 << 8) >> 16; return (u32)(u16)textureUFx4 | ((u32)(u16)textureVFx4 << 16); }


void Obj_DrawChoiceIndicators(ObjWindowChoiceState *choiceState, u32 depthOffset)
{
    s32 na;
    s32 textObjectId;
    s32 indicatorY;
    u8 choiceIndex;
    ObjChoiceIndicatorDrawInfo *indicatorDrawInfo;
    u32 t0, t1, t2, t3;
    indicatorDrawInfo = Obj_GetChoiceIndicatorDrawInfo();
    choiceIndex = 0;
    goto c1;
b1:
    {
        if (choiceState->choiceFlags[choiceIndex].confirmationDisabled == 1) {
            TextObject_SetColorById(choiceState->choiceTextObjectIds[choiceIndex], 0x4210);
            TextObject_SetAllGlyphPaletteOffsetsById(choiceState->choiceTextObjectIds[choiceIndex], 0);
        } else {
            TextObject_SetColorById(choiceState->choiceTextObjectIds[choiceIndex], 0x7fff);
            if (choiceIndex == choiceState->selectedChoiceIndex) TextObject_SetAllGlyphPaletteOffsetsById(choiceState->choiceTextObjectIds[choiceIndex], 9);
            else TextObject_SetAllGlyphPaletteOffsetsById(choiceState->choiceTextObjectIds[choiceIndex], 0);
        }
    }
    choiceIndex++;
c1:
    if (choiceIndex < choiceState->choiceCount) goto b1;
    REG(0x40004a8) = (indicatorDrawInfo->textureAddress >> 3) | (indicatorDrawInfo->textureFormat << 26) | (indicatorDrawInfo->textureWidthSizeCode << 20) | (indicatorDrawInfo->textureHeightSizeCode << 23) | 0x20000000;
    REG(0x40004a4) = 0x1f00c0;
    REG(0x40004ac) = indicatorDrawInfo->paletteAddress >> (4 - (indicatorDrawInfo->textureFormat == 2));
    REG(0x4000480) = 0x7fff;
    REG(0x4000500) = 1;
    choiceIndex = 0;
    goto c2;
b2:
    {
        textObjectId = choiceState->choiceTextObjectIds[choiceIndex];
        REG(0x4000444) = 0;
        indicatorY = TextObject_GetYById(textObjectId) + 4;
        REG(0x4000470) = TextObject_GetXById(textObjectId) - 0xc;
        REG(0x4000470) = indicatorY;
        REG(0x4000470) = -depthOffset;
        if (choiceIndex == choiceState->selectedChoiceIndex) {
            REG(0x4000488) = PK(indicatorDrawInfo->textureV[1][0], indicatorDrawInfo->textureU[1][0]);
            REG(0x400048c) = 0;
            REG(0x400048c) = 0;
            REG(0x4000488) = PK(indicatorDrawInfo->textureV[1][1], indicatorDrawInfo->textureU[1][1]);
            REG(0x400048c) = 0x80000;
            REG(0x400048c) = 0;
            REG(0x4000488) = PK(indicatorDrawInfo->textureV[1][2], indicatorDrawInfo->textureU[1][2]);
            REG(0x400048c) = 0x80008;
            REG(0x400048c) = 0;
            REG(0x4000488) = PK(indicatorDrawInfo->textureV[1][3], indicatorDrawInfo->textureU[1][3]);
            REG(0x400048c) = 8;
            REG(0x400048c) = 0;
        } else {
            REG(0x4000488) = PK(indicatorDrawInfo->textureV[0][0], indicatorDrawInfo->textureU[0][0]);
            REG(0x400048c) = 0;
            REG(0x400048c) = 0;
            REG(0x4000488) = PK(indicatorDrawInfo->textureV[0][1], indicatorDrawInfo->textureU[0][1]);
            REG(0x400048c) = 0x80000;
            REG(0x400048c) = 0;
            REG(0x4000488) = PK(indicatorDrawInfo->textureV[0][2], indicatorDrawInfo->textureU[0][2]);
            REG(0x400048c) = 0x80008;
            REG(0x400048c) = 0;
            REG(0x4000488) = PK(indicatorDrawInfo->textureV[0][3], indicatorDrawInfo->textureU[0][3]);
            REG(0x400048c) = 8;
            REG(0x400048c) = 0;
        }
        REG(0x4000448) = 1;
    }
    choiceIndex++;
c2:
    if (choiceIndex < choiceState->choiceCount) goto b2;
    REG(0x4000504) = 0;
}
