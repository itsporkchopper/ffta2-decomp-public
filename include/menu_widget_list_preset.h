#ifndef FFTA2_MENU_WIDGET_LIST_PRESET_H
#define FFTA2_MENU_WIDGET_LIST_PRESET_H

#include "types.h"

typedef struct {
    u8 visibleRowCount;
    u8 recordCount;
    u8 recordTypes[3];
    u8 viewCount;
    u8 views[4];
} MenuWidgetListPresetRecord;

typedef char MenuWidgetListPresetRecordSizeCheck[(sizeof(MenuWidgetListPresetRecord) == 10) ? 1 : -1];

extern MenuWidgetListPresetRecord gMenuWidgetListPresetVisibleRowCountBase[6];

#endif
