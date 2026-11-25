#include "types.h"
typedef struct { u32 id : 8; u32 p1 : 15; u32 b23 : 1; u32 alignment : 2; } UiTextElementBits;
typedef struct { s32 bufferAddress; s16 x; s16 y; s32 z; u32 text; u32 paletteIndex; u32 f14; u32 scale; u8 opacity; u8 f1d; u16 color; u8 f20_0 : 1; u8 f20_rest : 7; u8 pad[3]; } UiTextDrawParameters;
typedef struct { u8 pad[0x32]; s16 yOffset; s32 f34; s32 renderCounter; u8 pad2[2]; u8 opacity; u8 intensity; } UiTextRenderContextAccess;
typedef struct { u32 pad0; u32 pad1; UiTextElementBits fl; s16 x; s16 y; u16 width; u8 pad[6]; s32 bufferAddress; u32 f1c; u32 text; u16 color; u8 paletteIndex; } UiTextElementAccess;
extern void MI_CpuFill8(void *, u32, u32);
extern s32 Text_GetLineWidth(u32, u32);
extern s32 UiText_GetBufferAddress(UiTextElementAccess *);
extern void Text_DrawLine(UiTextDrawParameters *);
#pragma opt_propagation off
void UiText_DrawElement(UiTextElementAccess *textElement, UiTextRenderContextAccess *renderContext)
{
    UiTextDrawParameters drawParameters;
    s32 intensity;
    s32 x;
    s32 y;
    u16 color;
    u32 packed;
    u8 r, g, b;
    if (textElement->bufferAddress == -1 || textElement->text == 0) {
        return;
    }
    intensity = renderContext->intensity;
    x = textElement->x;
    y = (s16)(renderContext->yOffset + textElement->y);
    MI_CpuFill8(&drawParameters, 0, 0x24);
    drawParameters.z = -100;
    drawParameters.scale = 0x1000;
    drawParameters.opacity = 0x1f;
    drawParameters.paletteIndex = 0;
    drawParameters.color = 0x7fff;
    switch (textElement->fl.alignment) {
    case 1:
        x = (s16)(x + textElement->width - Text_GetLineWidth(textElement->text, textElement->f1c) - 1);
        break;
    case 2:
        x = (s16)(x + ((textElement->width - Text_GetLineWidth(textElement->text, textElement->f1c) - 1) >> 1));
        break;
    }
    color = textElement->color;
    b = (((color & 0x7c00) >> 10) * intensity) / 31;
    r = ((color & 0x1f) * intensity) / 31;
    g = (((color & 0x3e0) >> 5) * intensity) / 31;
    drawParameters.f20_0 = textElement->fl.b23;
    drawParameters.x = x;
    drawParameters.y = y;
    drawParameters.z = -renderContext->f34;
    packed = r | (g << 5) | (b << 10);
    drawParameters.scale = 0x1000;
    drawParameters.text = textElement->text;
    drawParameters.f14 = textElement->f1c;
    drawParameters.bufferAddress = UiText_GetBufferAddress(textElement);
    drawParameters.opacity = renderContext->opacity;
    drawParameters.paletteIndex = textElement->paletteIndex;
    drawParameters.color = packed;
    if (textElement->fl.b23) {
        renderContext->renderCounter += 1;
        renderContext->f34 -= 100;
    }
    Text_DrawLine(&drawParameters);
}
