#include "menu_widget_kinds.h"
u32 MenuWidget_TryGetCompositeMenuResult(MenuWidgetCompositeMenu *compositeMenu, u8 *resultOut)
{
    u8 resultCode = compositeMenu->resultCode;
    if (resultCode == 0) return 0;
    switch (resultCode) {
    case 0:
        return 0;
    default:
        break;
    }
    resultOut[0] = resultCode;
    resultOut[1] = compositeMenu->menuKind;
    *(u16 *)(resultOut + 2) = compositeMenu->contentId;
    return 1;
}
