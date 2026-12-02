#include "ui_list.h"

typedef struct UiScrollbarDrawInfo {
    s32 zTranslation;
    s16 xPosition;
    s16 yPosition;
    u8 height;
    u8 visibleRowCount;
    s16 rowCount;
    s16 thumbPosition;
    u8 trackColorIndex;
    u8 thumbColorIndex;
} UiScrollbarDrawInfo;

extern void UiList_DrawItems(UiObj *renderObject, UiList *listWidget, void *renderContext);
extern void UiScrollbar_InitDrawInfo(UiScrollbarDrawInfo *drawInfo, s32 source);
extern void UiScrollbar_Draw(UiScrollbarDrawInfo *drawInfo);
extern u32 UiList_GetVisibleRowCount(UiList *listWidget);
extern s32 _s32_div_f(s32 dividend, s32 divisor);
extern s32 Stub_ReturnZero(UiObj *s, s32 x);

s32 UiList_RenderHandler(UiObj *renderObject, s32 *message)
{
    UiScrollbarDrawInfo scrollbar;
    UiList *list;
    s32 scrollbarSideOffset;
    s32 messageId = *message;
    if (messageId != 1) {
        if (messageId == 0xb) {
    list = (UiList *)renderObject->parent;
    scrollbarSideOffset = 0;
    UiList_DrawItems(renderObject, list, renderObject->renderContext);
    if (list->scrollbarEnabled != 0 && list->hasScrollableRows != 0) {
        u32 visibleRowCount;
        s32 scrollbarPositionNumerator;
        s32 scrollbarX;
        UiScrollbar_InitDrawInfo(&scrollbar, scrollbarSideOffset);
        scrollbar.trackColorIndex = list->scrollbarTrackColorIndex;
        scrollbar.thumbColorIndex = list->scrollbarThumbColorIndex;
        scrollbar.zTranslation = -list->scrollbarDepthBase;
        if (list->scrollbarSideMode == 0) {
            scrollbarSideOffset += list->object.widthBits - 7;
        }
        scrollbarSideOffset += list->scrollbarXOffset;
        scrollbarX = -renderObject->x;
        scrollbarX += scrollbarSideOffset;
        scrollbar.xPosition = scrollbarX;
        scrollbar.yPosition = -renderObject->y;
        scrollbar.rowCount = list->rowCount;
        visibleRowCount = UiList_GetVisibleRowCount(list);
        scrollbar.visibleRowCount = visibleRowCount;
        scrollbar.height = list->cellHeight * (visibleRowCount & 0xff);
        if (list == 0) {
            scrollbarPositionNumerator = 0;
        } else {
            scrollbarPositionNumerator = list->columnCount * list->scrollRow + (list->scrollColumn + list->cursorColumn);
        }
        scrollbar.thumbPosition = _s32_div_f(scrollbarPositionNumerator, list->columnCount);
        UiScrollbar_Draw(&scrollbar);
    }
        } else {
            return Stub_ReturnZero(renderObject, 0);
        }
    }
    return 0;
}
