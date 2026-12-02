#include "types.h"

extern void ItemMenu_ReleaseListResources(u32 task, s32 b);
extern void ItemMenu_ResetEquipmentItemState(void);
extern void Overlay_UnloadCurrent(void);
extern void EventScript_StartQueuedModeScript(s32 mode);

void Shop_ExitToQueuedSceneScript(u8 *self)
{
    ItemMenu_ReleaseListResources((u32)self, 0);
    ItemMenu_ResetEquipmentItemState();
    Overlay_UnloadCurrent();
    EventScript_StartQueuedModeScript(5);
    for (;;) {
        (*(void (**)(s32))(self + 0xc))(1);
    }
}
