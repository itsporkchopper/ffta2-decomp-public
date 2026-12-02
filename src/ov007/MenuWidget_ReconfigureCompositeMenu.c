#include "menu_widget_kinds.h"
extern void MenuWidget_ConfigureCompositeMenu(MenuWidgetCompositeMenu *compositeMenu, u32 menuKind, u32 contentId, void *initialPageSelection);
extern void MenuWidget_SetContentPanelVariant(MenuWidgetContentPanel *contentPanel, u32 menuKind, u32 contentId);
extern void MenuWidget_RefreshEntryContentPanel(MenuWidgetContentPanel *contentPanel);
u32 MenuWidget_ReconfigureCompositeMenu(MenuWidgetCompositeMenu *compositeMenu, u32 menuKind, u32 contentId, u8 *pageSelection)
{
    if (compositeMenu == 0) return 0;
    if (compositeMenu->widget.kind != MENU_WIDGET_KIND_COMPOSITE_MENU) return 0;
    if (pageSelection != 0) pageSelection[1] = 0;
    MenuWidget_ConfigureCompositeMenu(compositeMenu, menuKind, contentId, pageSelection);
    if (compositeMenu->contentPanel != 0) {
        MenuWidget_SetContentPanelVariant(compositeMenu->contentPanel, menuKind, contentId);
        MenuWidget_RefreshEntryContentPanel(compositeMenu->contentPanel);
    }
    compositeMenu->flagsWord |= 2;
    return 1;
}
