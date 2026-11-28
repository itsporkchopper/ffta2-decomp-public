#include "types.h"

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

typedef struct UiListScrollbarRenderPrefixView {
    u8 pad0[0x1c];
    s16 xPosition;
    s16 yPosition;
    u16 width;
    u8 pad22[0x74];
    s16 cellHeight;
    u8 pad98[4];
    s16 rowCount;
    s16 columnCount;
    u8 pada0[2];
    s16 cursorColumn;
    u8 pada4[2];
    s16 scrollRow;
    s16 scrollColumn;
    s16 hasScrollableRows;
    u8 scrollbarTrackColorIndex;
    u8 scrollbarThumbColorIndex;
    s16 scrollbarXOffset;
    s32 scrollbarDepthBase;
    u8 padb4[0x10];
    s32 scrollbarSideMode : 2;
    s32 mid : 5;
    s32 scrollbarEnabled : 1;
} UiListScrollbarRenderPrefixView;

typedef struct UiListRenderObjectView {
    u8 pad0[4];
    UiListScrollbarRenderPrefixView *list;
    u8 pad8[0x14];
    s16 xOffset;
    s16 yOffset;
    u8 pad20[0x24];
    void *renderContext;
} UiListRenderObjectView;

extern void UiList_DrawItems(UiListRenderObjectView *renderObject, UiListScrollbarRenderPrefixView *listWidget, void *renderContext);
extern void UiScrollbar_InitDrawInfo(UiScrollbarDrawInfo *drawInfo, s32 source);
extern void UiScrollbar_Draw(UiScrollbarDrawInfo *drawInfo);
extern u32 UiList_GetVisibleRowCount(UiListScrollbarRenderPrefixView *listWidget);
extern s32 _s32_div_f(s32 dividend, s32 divisor);
extern s32 Stub_ReturnZero(UiListRenderObjectView *s, s32 x);

s32 UiList_RenderHandler(UiListRenderObjectView *renderObject, s32 *message)
{
    UiScrollbarDrawInfo scrollbar;
    UiListScrollbarRenderPrefixView *list;
    s32 scrollbarSideOffset;
    s32 messageId = *message;
    if (messageId != 1) {
        if (messageId == 0xb) {
    list = renderObject->list;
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
            scrollbarSideOffset += list->width - 7;
        }
        scrollbarSideOffset += list->scrollbarXOffset;
        scrollbarX = -renderObject->xOffset;
        scrollbarX += scrollbarSideOffset;
        scrollbar.xPosition = scrollbarX;
        scrollbar.yPosition = -renderObject->yOffset;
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
