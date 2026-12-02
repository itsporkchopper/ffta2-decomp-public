#ifndef MENU_WIDGET_VISIBILITY_PRESET_H
#define MENU_WIDGET_VISIBILITY_PRESET_H

#include "types.h"

typedef struct {
    u32 visibilityBit;
    const u8 *elementListDescriptor;
} MenuWidgetVisibilityGroup;

typedef struct {
    MenuWidgetVisibilityGroup groups[3];
} MenuWidgetVisibilityPreset;

extern const MenuWidgetVisibilityPreset gMenuWidgetListRowVisibilityPresets[10];
extern const MenuWidgetVisibilityPreset gMenuWidgetPanelVisibilityPresets[10];

#endif
