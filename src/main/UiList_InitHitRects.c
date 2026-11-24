#include "types.h"

typedef struct UiListHitRectView {
    u8 pad[0x8c];
    void *hitRects;
    u8 pad2[0x34];
    u32 pad0 : 12;
    u32 flag : 1;
    u32 rest : 19;
} UiListHitRectView;

extern void HitRects_Init(void *p);
extern void UiList_AddGridHitRects(UiListHitRectView *w, void *p, s32 a, s32 b);
extern void UiList_AddScrollbarHitRects(UiListHitRectView *w, void *p);

void UiList_InitHitRects(UiListHitRectView *list, void *hitRects, s32 elementId, u32 b)
{
    HitRects_Init(hitRects);
    list->hitRects = hitRects;
    list->flag = b;
    if (b != 0) {
        return;
    }
    UiList_AddGridHitRects(list, hitRects, elementId, 1);
    UiList_AddScrollbarHitRects(list, hitRects);
}
