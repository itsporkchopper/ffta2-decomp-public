#include "types.h"

extern void ItemMenu_ReleaseListResources(u32 a, s32 b);
extern void func_0210a5b8(void);
extern void Overlay_UnloadCurrent(void);
extern void EventScript_StartQueuedModeScript(s32 a);

void Shop_ExitToQueuedSceneScript(u8 *self)
{
    ItemMenu_ReleaseListResources((u32)self, 0);
    func_0210a5b8();
    Overlay_UnloadCurrent();
    EventScript_StartQueuedModeScript(5);
    for (;;) {
        (*(void (**)(s32))(self + 0xc))(1);
    }
}
