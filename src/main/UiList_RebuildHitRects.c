#include "types.h"

extern s32 HitRects_IsRegistered(void *hitRects);
extern void HitRects_Unregister(void *hitRects);
extern void UiList_InitHitRects(void *listWidget, void *hitRects, s32 elementId, u32 skipHitRectPopulation);
extern void HitRects_Register(void *hitRects);
extern void HitRects_SetEnabled(void *hitRects, u32 enabled);

void UiList_RebuildHitRects(void *list, u8 *hitRects, s32 elementId, u32 skipHitRectPopulation)
{
    s32 wasRegistered;

    if (list == 0 || hitRects == 0) {
        return;
    }
    wasRegistered = HitRects_IsRegistered(hitRects);
    if (wasRegistered != 0) {
        HitRects_Unregister(hitRects);
    }
    UiList_InitHitRects(list, hitRects, elementId, skipHitRectPopulation);
    if (wasRegistered != 0) {
        HitRects_Register(hitRects);
    }
    HitRects_SetEnabled(hitRects, hitRects[0x142]);
}
