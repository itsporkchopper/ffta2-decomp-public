#include "types.h"

extern s32 HitRects_IsRegistered(void *p);
extern void HitRects_Unregister(void *p);
extern void UiList_InitHitRects(void *w, void *p, s32 a, u32 b);
extern void HitRects_Register(void *p);
extern void HitRects_SetEnabled(void *p, u32 b);

void UiList_RebuildHitRects(void *list, u8 *hitRects, s32 elementId, u32 b)
{
    s32 wasRegistered;

    if (list == 0 || hitRects == 0) {
        return;
    }
    wasRegistered = HitRects_IsRegistered(hitRects);
    if (wasRegistered != 0) {
        HitRects_Unregister(hitRects);
    }
    UiList_InitHitRects(list, hitRects, elementId, b);
    if (wasRegistered != 0) {
        HitRects_Register(hitRects);
    }
    HitRects_SetEnabled(hitRects, hitRects[0x142]);
}
