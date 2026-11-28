#include "types.h"

typedef struct {
    u32 inlineGraphicId;
    u8 xOffset;
    u8 yOffset;
    u8 occupied : 1;
    u8 pad7;
} TextObjectInlineGraphicSlot;

typedef struct {
    u32 pad0 : 1;
    u32 b1 : 1;
    u32 b2 : 1;
    u32 b3 : 1;
} Q0;

typedef struct {
    u8 pad0[0x270];
    u32 b0 : 1;
    u32 b1 : 1;
    u32 b2 : 1;
    u32 b3 : 1;
} Q;

typedef struct TextObjectInlineDrawPrefixView {
    u8 pad0[4];
    struct TextObjectInlineDrawPrefixView *next;
    s16 objectId;
    s16 positionX;
    s16 positionY;
    s16 fe;
    s32 positionZ;
    u8 pad14[0x1c - 0x14];
    s32 revealDelay;
    u8 visible : 1;
    u8 pad21[0x120 - 0x21];
    Q *q;
    u16 vertexColor;
    u8 polygonAlpha;
    u8 pad127;
    TextObjectInlineGraphicSlot inlineGraphics[4];
} TextObjectInlineDrawPrefixView;

typedef struct {
    s32 graphicId;
    s32 x;
    s32 y;
    s32 z;
    u8 alpha;
    u8 pad11;
    u16 color;
} UiInlineGraphicDrawParameters;

extern TextObjectInlineDrawPrefixView *gTextObjectLists;
extern u32 data_04000440;
extern void TextObject_DrawGlyphQuads(TextObjectInlineDrawPrefixView *textObject, s32 v);
extern void UiInlineGraphic_DrawQuad(UiInlineGraphicDrawParameters *parameters);

#pragma opt_lifetimes off
#pragma opt_strength_reduction off
void TextObject_DrawListWithInlineGraphics(void)
{
    UiInlineGraphicDrawParameters drawParameters;
    TextObjectInlineGraphicSlot *inlineGraphics;
    TextObjectInlineGraphicSlot *inlineGraphic;
    s32 inlineGraphicIndex;
    s32 v;
    TextObjectInlineDrawPrefixView *textObject;
    s32 z;
    z = 0;
    *(vu32 *)0x04000440 = 1;
    textObject = gTextObjectLists;
    goto c1;
b1:
    v = 1;
    if (textObject->q != 0) {
        if (textObject->q->b1 == 0 || textObject->q->b3 != 0) {
            v = z;
        }
    }
    TextObject_DrawGlyphQuads(textObject, v);
    textObject = textObject->next;
c1:
    if (textObject != 0) goto b1;
    textObject = gTextObjectLists;
    goto c2;
b2:
    if (textObject->polygonAlpha > 1) {
        if (textObject->visible == 1 && textObject->revealDelay == 0) {
            drawParameters.alpha = textObject->polygonAlpha;
            drawParameters.z = textObject->positionZ;
            drawParameters.color = textObject->vertexColor;
            inlineGraphicIndex = 0;
            goto c3;
b3:
            inlineGraphics = textObject->inlineGraphics;
            inlineGraphic = &inlineGraphics[inlineGraphicIndex];
            if (inlineGraphic->occupied != 0) {
                drawParameters.graphicId = inlineGraphic->inlineGraphicId;
                drawParameters.x = textObject->positionX + inlineGraphic->xOffset;
                drawParameters.y = textObject->positionY + inlineGraphic->yOffset;
                UiInlineGraphic_DrawQuad(&drawParameters);
            }
            inlineGraphicIndex++;
c3:
            if (inlineGraphicIndex < 4) goto b3;
        }
    }
    textObject = textObject->next;
c2:
    if (textObject != 0) goto b2;
}
