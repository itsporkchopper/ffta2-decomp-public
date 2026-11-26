#include "types.h"

extern void *UiElement_FindById(void *, int);
extern void UiElement_SetVisibleWithChildren(void *, int);

void MenuWidget_HideContentElements(u8 *a)
{
    if (a == 0) {
        return;
    }
    *(u32 *)(a + 0x2ec) |= 0x40;
    UiElement_SetVisibleWithChildren(UiElement_FindById(a + 0x24, 0), 0);
    UiElement_SetVisibleWithChildren(UiElement_FindById(a + 0x24, 10), 0);
    UiElement_SetVisibleWithChildren(UiElement_FindById(a + 0x24, 0x14), 0);
    UiElement_SetVisibleWithChildren(UiElement_FindById(a + 0x24, 0x17), 0);
    UiElement_SetVisibleWithChildren(UiElement_FindById(a + 0x24, 0x41), 0);
    UiElement_SetVisibleWithChildren(UiElement_FindById(a + 0x24, 0x6d), 0);
}
