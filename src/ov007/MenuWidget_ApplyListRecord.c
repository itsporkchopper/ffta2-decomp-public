#include "menu_widget_kinds.h"

extern void MI_CpuCopy8(void *sourceAddress, void *destination, u32 byteCount);
extern void MenuWidget_ConfigureListRecordGrid(MenuWidgetList *window, MenuWidgetListSelectionRecord *record, u32 configureMinimumRows);
extern void MenuWidget_ApplyListImagePreset(MenuWidgetList *window, u32 presetIndex);

void MenuWidget_ApplyListRecord(MenuWidgetList *window, MenuWidgetListSelectionRecord *record, u32 configureMinimumRows)
{
    if (record->contentSelector >= 10) return;
    MI_CpuCopy8(record, &window->record, sizeof(MenuWidgetListSelectionRecord));
    MenuWidget_ConfigureListRecordGrid(window, record, configureMinimumRows);
    MenuWidget_ApplyListImagePreset(window, record->contentSelector);
}
