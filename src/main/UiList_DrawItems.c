#pragma optimization_level 3
#include "types.h"
#pragma opt_propagation off


typedef struct R { s16 x, y; u16 w, h; } R;
typedef struct UiRenderContextView {
    u8 pad0[0x32];
    s16 f32;
    s32 f34;
    s32 f38;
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
    s16 f1c;
    s16 f1e;
    u8 pad20[4];
    u8 pad24[0x12];
    u8 processedCellCount;
    u8 pad37[5];
    u32 f3c;
    s32 f40_ : 4;
    s32 f44 : 8;
} UiListRenderObjectView;

typedef struct UiListDrawView {
    u8 pad0[0x1c];
    u16 x;
    u16 y;
    u16 width;
    u16 height;
    u8 pad24[0x60];
    void *drawContext;
    u8 pad88[0x0c];
    s16 cellWidth;
    s16 cellHeight;
    u8 pad98[4];
    s16 rowCount;
    s16 columnCount;
    s16 itemCount;
    u8 pada2[0x0e];
    s32 fb0;
    u8 padb4[0x14];
    UiListDrawCallback drawCallback;
} UiListDrawView;

extern s32 UiRect_TestOverlap(R *a, R *b);
extern void UiElements_RestoreEnabledFlags(void *p);
extern void UiElements_Draw(void *a, void *b, s32 x, s32 y, s32 z);

#define HW_PUSH ((vu32 *)0x4000444)

void UiList_DrawItems(UiListRenderObjectView *self, UiListDrawView *list, UiRenderContextView *renderContext)
{
    UiRenderContextView cellContext;
    s32 t14;
    u8 *processedCellCount;
    s32 px;
    s32 row;
    s32 col;
    u8 *elements;
    s32 maxA;
    s32 maxB;
    UiListDrawCallback cb;
    R cellRect;
    s32 idx;
    R viewportRect;
    cb = list->drawCallback;
    if (cb == 0 || list->itemCount == 0) {
        return;
    }
    { u16 x = list->x; u16 y = list->y;
      viewportRect.x = x; viewportRect.y = y;
      { u16 w = list->width; u16 h = list->height;
        viewportRect.w = w; viewportRect.h = h; }
    }
    cellRect.x = self->f1c + viewportRect.x;
    cellRect.y = self->f1e + viewportRect.y;
    cellRect.w = list->cellWidth;
    cellRect.h = list->cellHeight;
    cellContext = *renderContext;
    idx = 0;
    self->processedCellCount = 0;
    self->f3c = 0xffff;
    maxA = renderContext->f34;
    maxB = renderContext->f38;
    row = 0;
    goto rowcond;
rowbody:
    elements = (u8 *)self + 0x24;
    cellRect.x = self->f1c + viewportRect.x;
    col = 0;
    goto colcond;
colbody:
    if (idx >= list->itemCount) goto next;
    t14 = list->cellHeight * row;
    px = list->cellWidth * col;
    if (UiRect_TestOverlap(&viewportRect, &cellRect) == 0) goto step;
    UiElements_RestoreEnabledFlags(elements);
    if (cb(list->drawContext, elements, &cellContext, idx) == 0) {
        (*processedCellCount)++;
        goto next;
    }
    cellContext.f32 = self->f44;
    cellContext.f34 = renderContext->f34;
    cellContext.f38 = renderContext->f38;
    HW_PUSH[0] = 0;
    HW_PUSH[0xb] = px;
    HW_PUSH[0xb] = t14;
    HW_PUSH[0xb] = 0;
    UiElements_Draw(elements, &cellContext, (s16)px, (s16)t14, 0x1000);
    HW_PUSH[1] = 1;
    if (maxB < cellContext.f38) {
        maxB = cellContext.f38;
    }
    if (maxA > cellContext.f34) {
        maxA = cellContext.f34;
    }
    (*processedCellCount)++;
    if (self->f3c != 0xffff) {
        list->fb0 = self->f3c;
    }
step:
    cellRect.x = cellRect.x + list->cellWidth;
next:
    col++;
    idx++;
colcond:
    processedCellCount = elements + 0x12;
    if (col < list->columnCount) goto colbody;
    row++;
    cellRect.y = cellRect.y + list->cellHeight;
rowcond:
    if (row < list->rowCount) goto rowbody;
    renderContext->f34 = maxA;
    renderContext->f38 = maxB;
    if (self->f3c == 0xffff) {
        list->fb0 = maxA;
    }
}
