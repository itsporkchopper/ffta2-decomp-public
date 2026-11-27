#include "types.h"
#pragma opt_lifetimes off
extern u8 *SystemData_GetMenuEntryDefinition(u32 a);
extern void *UiElement_FindById(void *a, u32 b);
extern void UiText_SetMessage(void *a, u32 b, u32 c);
extern void UiText_Clear(void *a);
extern u32 MenuWidget_IsEntryDispatchAllowed(u32 a);
extern u32 MenuWidget_IsEntryCancellationAllowed(u32 a, u32 b);

void MenuWidget_UpdateEntryDetailMessages(u8 *a, u32 b) {
    u8 *t;
    void *o;
    u16 v;
    u32 i;
    t = SystemData_GetMenuEntryDefinition(*(u16 *)(a + 0x88));
    if (t == 0) {
        return;
    }
    o = UiElement_FindById(a + 0x24, 0x43);
    if (b) {
        UiText_SetMessage(o, 0x4282, 0);
    } else {
        UiText_Clear(o);
    }
    v = t[0x2d] + 0x428b;
    o = UiElement_FindById(a + 0x24, 0x44);
    if (b) {
        UiText_SetMessage(o, v, 0);
    } else {
        UiText_Clear(o);
    }
    o = UiElement_FindById(a + 0x24, 0x46);
    if (b) {
        UiText_SetMessage(o, 0x4283, 0);
    } else {
        UiText_Clear(o);
    }
    v = MenuWidget_IsEntryDispatchAllowed(*(u16 *)(a + 0x88)) ? 0x4284 : 0x4285;
    o = UiElement_FindById(a + 0x24, 0x67);
    if (b) {
        UiText_SetMessage(o, v, 0);
    } else {
        UiText_Clear(o);
    }
    v = MenuWidget_IsEntryCancellationAllowed(*(u16 *)(a + 0x88), 0) ? 0x4289 : 0x428a;
    o = UiElement_FindById(a + 0x24, 0x6c);
    if (b) {
        UiText_SetMessage(o, v, 0);
    } else {
        UiText_Clear(o);
    }
}
