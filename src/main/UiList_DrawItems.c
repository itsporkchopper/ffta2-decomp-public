#pragma optimization_level 3
#include "types.h"
#pragma opt_propagation off


typedef struct UiListClipRect { s16 x, y; u16 width, height; } UiListClipRect;
typedef struct UiRenderContextView {
    u8 pad0[0x32];
    s16 elementYOffset;
    s32 drawDepth;
    s32 renderCounter;
    u8 pad3c[4];
} UiRenderContextView;

typedef s32 (*UiListDrawCallback)(void *a, void *b, void *c, s32 d);

typedef struct O {
    u16 f1c;
    u16 f1e;
    u16 f20;
    u16 f22;
} O_;

typedef struct UiListRenderObjectView {
    u8 pad0[0x1c];
    s16 xOffset;
    s16 yOffset;
    u8 pad20[4];
    u8 pad24[0x12];
    u8 processedCellCount;
    u8 pad37[5];
    u32 capturedElementDepth;
    s32 f40_ : 4;
    s32 elementYOffset : 8;
} UiListRenderObjectView;

typedef struct UiListDrawView {
    u8 pad0[0x1c];
    u16 x;
    u16 y;
    u16 width;
    u16 height;
    u8 pad24[0x60];
    void *itemDrawCallbackContext;
    u8 pad88[0x0c];
    s16 cellWidth;
    s16 cellHeight;
    u8 pad98[4];
    s16 rowCount;
    s16 columnCount;
    s16 itemCount;
    u8 pada2[0x0e];
    s32 scrollbarDepthBase;
    u8 padb4[0x14];
    UiListDrawCallback drawCallback;
} UiListDrawView;

extern s32 UiRect_TestOverlap(UiListClipRect *firstRect, UiListClipRect *secondRect);
extern void UiElements_RestoreEnabledFlags(void *elementStorage);
extern void UiElements_Draw(void *elementStorage, void *renderContext, s32 offsetX, s32 offsetY, s32 xyScaleFx12);

#define HW_PUSH ((vu32 *)0x4000444)

void UiList_DrawItems(UiListRenderObjectView *renderObject, UiListDrawView *listWidget, UiRenderContextView *renderContext)
{
    UiRenderContextView cellContext;
    s32 rowOffsetY;
    u8 *processedCellCount;
    s32 columnOffsetX;
    s32 row;
    s32 col;
    u8 *elementStorage;
    s32 minimumDrawDepth;
    s32 maximumRenderCounter;
    UiListDrawCallback drawCallback;
    UiListClipRect cellRect;
    s32 itemIndex;
    UiListClipRect viewportRect;
    drawCallback = listWidget->drawCallback;
    if (drawCallback == 0 || listWidget->itemCount == 0) {
        return;
    }
    { u16 viewportXBits = listWidget->x; u16 viewportYBits = listWidget->y;
      viewportRect.x = viewportXBits; viewportRect.y = viewportYBits;
      { u16 viewportWidth = listWidget->width; u16 viewportHeight = listWidget->height;
        viewportRect.width = viewportWidth; viewportRect.height = viewportHeight; }
    }
    cellRect.x = renderObject->xOffset + viewportRect.x;
    cellRect.y = renderObject->yOffset + viewportRect.y;
    cellRect.width = listWidget->cellWidth;
    cellRect.height = listWidget->cellHeight;
    cellContext = *renderContext;
    itemIndex = 0;
    renderObject->processedCellCount = 0;
    renderObject->capturedElementDepth = 0xffff;
    minimumDrawDepth = renderContext->drawDepth;
    maximumRenderCounter = renderContext->renderCounter;
    row = 0;
    goto rowcond;
rowbody:
    elementStorage = (u8 *)renderObject + 0x24;
    cellRect.x = renderObject->xOffset + viewportRect.x;
    col = 0;
    goto colcond;
colbody:
    if (itemIndex >= listWidget->itemCount) goto next;
    rowOffsetY = listWidget->cellHeight * row;
    columnOffsetX = listWidget->cellWidth * col;
    if (UiRect_TestOverlap(&viewportRect, &cellRect) == 0) goto step;
    UiElements_RestoreEnabledFlags(elementStorage);
    if (drawCallback(listWidget->itemDrawCallbackContext, elementStorage, &cellContext, itemIndex) == 0) {
        (*processedCellCount)++;
        goto next;
    }
    cellContext.elementYOffset = renderObject->elementYOffset;
    cellContext.drawDepth = renderContext->drawDepth;
    cellContext.renderCounter = renderContext->renderCounter;
    HW_PUSH[0] = 0;
    HW_PUSH[0xb] = columnOffsetX;
    HW_PUSH[0xb] = rowOffsetY;
    HW_PUSH[0xb] = 0;
    UiElements_Draw(elementStorage, &cellContext, (s16)columnOffsetX, (s16)rowOffsetY, 0x1000);
    HW_PUSH[1] = 1;
    if (maximumRenderCounter < cellContext.renderCounter) {
        maximumRenderCounter = cellContext.renderCounter;
    }
    if (minimumDrawDepth > cellContext.drawDepth) {
        minimumDrawDepth = cellContext.drawDepth;
    }
    (*processedCellCount)++;
    if (renderObject->capturedElementDepth != 0xffff) {
        listWidget->scrollbarDepthBase = renderObject->capturedElementDepth;
    }
step:
    cellRect.x = cellRect.x + listWidget->cellWidth;
next:
    col++;
    itemIndex++;
colcond:
    processedCellCount = elementStorage + 0x12;
    if (col < listWidget->columnCount) goto colbody;
    row++;
    cellRect.y = cellRect.y + listWidget->cellHeight;
rowcond:
    if (row < listWidget->rowCount) goto rowbody;
    renderContext->drawDepth = minimumDrawDepth;
    renderContext->renderCounter = maximumRenderCounter;
    if (renderObject->capturedElementDepth == 0xffff) {
        listWidget->scrollbarDepthBase = minimumDrawDepth;
    }
}
