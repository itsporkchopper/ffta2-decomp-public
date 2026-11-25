#include "types.h"

typedef struct UiScrollbarDrawInfo {
    s32 f0;
    s16 f4;
    s16 f6;
    u8 f8;
    u8 f9;
    s16 fa;
    s16 fc;
    u8 fe;
    u8 ff;
} UiScrollbarDrawInfo;

typedef struct UiListScrollbarView {
    u8 pad0[0x1c];
    s16 f1c;
    s16 f1e;
    u16 h20;
    u8 pad22[0x74];
    s16 cellHeight;
    u8 pad98[4];
    s16 rowCount;
    s16 columnCount;
    u8 pada0[2];
    s16 fa2;
    u8 pada4[2];
    s16 fa6;
    s16 fa8;
    s16 faa;
    u8 fac;
    u8 fad;
    s16 fae;
    s32 fb0;
    u8 padb4[0x10];
    s32 lo : 2;
    s32 mid : 5;
    s32 b7 : 1;
} UiListScrollbarView;

typedef struct UiListRenderObjectView {
    u8 pad0[4];
    UiListScrollbarView *list;
    u8 pad8[0x14];
    s16 x;
    s16 y;
    u8 pad20[0x24];
    void *renderContext;
} UiListRenderObjectView;

extern void UiList_DrawItems(UiListRenderObjectView *s, UiListScrollbarView *t, void *p);
extern void UiScrollbar_InitDrawInfo(UiScrollbarDrawInfo *w, s32 x);
extern void UiScrollbar_Draw(UiScrollbarDrawInfo *w);
extern u32 UiList_GetVisibleRowCount(UiListScrollbarView *t);
extern s32 _s32_div_f(s32 a, s32 b);
extern s32 Stub_ReturnZero(UiListRenderObjectView *s, s32 x);

s32 UiList_RenderHandler(UiListRenderObjectView *renderObject, s32 *msg)
{
    UiScrollbarDrawInfo scrollbar;
    UiListScrollbarView *list;
    s32 x;
    s32 messageId = *msg;
    if (messageId != 1) {
        if (messageId == 0xb) {
    list = renderObject->list;
    x = 0;
    UiList_DrawItems(renderObject, list, renderObject->renderContext);
    if (list->b7 != 0 && list->faa != 0) {
        u32 v;
        s32 n;
        s32 nx;
        UiScrollbar_InitDrawInfo(&scrollbar, x);
        scrollbar.fe = list->fac;
        scrollbar.ff = list->fad;
        scrollbar.f0 = -list->fb0;
        if (list->lo == 0) {
            x += list->h20 - 7;
        }
        x += list->fae;
        nx = -renderObject->x;
        nx += x;
        scrollbar.f4 = nx;
        scrollbar.f6 = -renderObject->y;
        scrollbar.fa = list->rowCount;
        v = UiList_GetVisibleRowCount(list);
        scrollbar.f9 = v;
        scrollbar.f8 = list->cellHeight * (v & 0xff);
        if (list == 0) {
            n = 0;
        } else {
            n = list->columnCount * list->fa6 + (list->fa8 + list->fa2);
        }
        scrollbar.fc = _s32_div_f(n, list->columnCount);
        UiScrollbar_Draw(&scrollbar);
    }
        } else {
            return Stub_ReturnZero(renderObject, 0);
        }
    }
    return 0;
}
