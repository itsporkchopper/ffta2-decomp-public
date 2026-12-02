#include "menu_widget_kinds.h"
extern void MI_CpuFill8(void *destination, u32 fillValue, u32 byteCount);
extern void MenuWidget_CopyCompositePageSelection(MenuWidgetCompositeMenu *compositeMenu, u8 *pageSelection);
u32 MenuWidget_TryCopyCompositePageSelection(MenuWidgetCompositeMenu *compositeMenu, u8 *pageSelection)
{
    if (compositeMenu == 0 || pageSelection == 0) return 0;
    MI_CpuFill8(pageSelection, 0, 2);
    if (compositeMenu->widget.kind == MENU_WIDGET_KIND_COMPOSITE_MENU) {
        MenuWidget_CopyCompositePageSelection(compositeMenu, pageSelection);
    } else {
        return 0;
    }
    return 1;
}
