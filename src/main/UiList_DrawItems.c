#pragma optimization_level 3
#include "ui_list.h"
#pragma opt_propagation off


typedef struct UiListClipRect { s16 x, y; u16 width, height; } UiListClipRect;
typedef struct UiRenderContextView {
    u8 pad0[0x32];
    s16 elementYOffset;
    s32 drawDepth;
    s32 renderCounter;
    u8 pad3c[4];
} UiRenderContextView;

extern s32 UiRect_TestOverlap(UiListClipRect *firstRect, UiListClipRect *secondRect);
extern void UiElements_RestoreEnabledFlags(void *elementStorage);
extern void UiElements_Draw(void *elementStorage, void *renderContext, s32 offsetX, s32 offsetY, s32 xyScaleFx12);

#define HW_PUSH ((vu32 *)0x4000444)

void UiList_DrawItems(UiObj *renderObject, UiList *listWidget, UiRenderContextView *renderContext)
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
    { u16 viewportXBits = listWidget->object.xBits; u16 viewportYBits = listWidget->object.yBits;
      viewportRect.x = viewportXBits; viewportRect.y = viewportYBits;
      { u16 viewportWidth = listWidget->object.widthBits; u16 viewportHeight = listWidget->object.heightBits;
        viewportRect.width = viewportWidth; viewportRect.height = viewportHeight; }
    }
    cellRect.x = renderObject->x + viewportRect.x;
    cellRect.y = renderObject->y + viewportRect.y;
    cellRect.width = listWidget->cellWidth;
    cellRect.height = listWidget->cellHeight;
    cellContext = *renderContext;
    itemIndex = 0;
    renderObject->elementStorage.currentCellIndex = 0;
    renderObject->elementStorage.capturedDrawDepth = 0xffff;
    minimumDrawDepth = renderContext->drawDepth;
    maximumRenderCounter = renderContext->renderCounter;
    row = 0;
    goto rowcond;
rowbody:
    elementStorage = (u8 *)renderObject + 0x24;
    cellRect.x = renderObject->x + viewportRect.x;
    col = 0;
    goto colcond;
colbody:
    if (itemIndex >= listWidget->itemCount) goto next;
    rowOffsetY = listWidget->cellHeight * row;
    columnOffsetX = listWidget->cellWidth * col;
    if (UiRect_TestOverlap(&viewportRect, &cellRect) == 0) goto step;
    UiElements_RestoreEnabledFlags(elementStorage);
    if (drawCallback(listWidget->drawCallbackContext, elementStorage, &cellContext, itemIndex) == 0) {
        (*processedCellCount)++;
        goto next;
    }
    cellContext.elementYOffset = renderObject->elementStorage.listRowTextYOffsetSigned;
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
    if (renderObject->elementStorage.capturedDrawDepth != 0xffff) {
        listWidget->scrollbarDepthBase = renderObject->elementStorage.capturedDrawDepth;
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
    if (renderObject->elementStorage.capturedDrawDepth == 0xffff) {
        listWidget->scrollbarDepthBase = minimumDrawDepth;
    }
}
