#include "types.h"

typedef struct {
    u8 pad0[0x14];
    s16 screenX;
    s16 screenY;
    u8 pad18[0x14];
    u8 alpha;
    u8 pad2d;
    u16 colorRgb5;
    u8 pad30[6];
    u16 lineWidth;
} TextLineScreenPositionEntryView;

typedef struct {
    u8 pad[0x1c];
    TextLineScreenPositionEntryView *lineListEntry;
} TextLinePositionDisplayNodePrefixView;

typedef struct {
    u32 lo : 14;
    u32 horizontalAlignmentMode : 2;
    u32 hi : 16;
    u8 pad4[0x14];
    s16 alignmentWidth;
} TextLineAlignmentKeyframePrefixView;

typedef struct {
    u32 displayResourceEntry;
    TextLineAlignmentKeyframePrefixView *selectedDrawKeyframe;
    TextLinePositionDisplayNodePrefixView *sourceDisplayNode;
    u8 padc[8];
    s32 drawAlpha;
    u16 drawVertexColorRgb5;
} TextLineDrawContextPrefixView;

typedef struct {
    u8 pad[0x24];
    s32 translationX;
    s32 translationY;
} TextLineTransformPrefixView;

extern void Map_GetViewPosition(s16 *viewXOut, s16 *viewYOut);

void Text_UpdateLineListEntryScreenPosition(TextLineTransformPrefixView *nodeTransform, u32 displayInstance, TextLineDrawContextPrefixView *drawContext)
{
    s16 viewX;
    s16 viewY;
    TextLinePositionDisplayNodePrefixView *displayNode;
    if (((u32 *)displayInstance)[3] == 0 || drawContext->sourceDisplayNode == 0) return;
    Map_GetViewPosition(&viewX, &viewY);
    displayNode = drawContext->sourceDisplayNode;
    displayNode->lineListEntry->alpha = drawContext->drawAlpha;
    displayNode->lineListEntry->colorRgb5 = drawContext->drawVertexColorRgb5;
    displayNode->lineListEntry->screenX = nodeTransform->translationX - viewX;
    displayNode->lineListEntry->screenY = nodeTransform->translationY - viewY;
    switch (drawContext->selectedDrawKeyframe->horizontalAlignmentMode) {
    case 1:
        displayNode->lineListEntry->screenX = displayNode->lineListEntry->screenX + (drawContext->selectedDrawKeyframe->alignmentWidth >> 1);
        displayNode->lineListEntry->screenX = displayNode->lineListEntry->screenX - (displayNode->lineListEntry->lineWidth >> 1);
        break;
    case 2:
        displayNode->lineListEntry->screenX = displayNode->lineListEntry->screenX + (displayNode->lineListEntry->lineWidth >> 1);
        break;
    }
}
