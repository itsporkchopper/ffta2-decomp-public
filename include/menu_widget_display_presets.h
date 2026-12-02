#ifndef FFTA2_MENU_WIDGET_DISPLAY_PRESETS_H
#define FFTA2_MENU_WIDGET_DISPLAY_PRESETS_H

#include "types.h"

typedef struct {
    u8 category;
    u8 textureRectIndex;
    u8 paletteIndex;
} MenuWidgetImageStyleMapping;

typedef struct {
    u8 elementActions[4];
} MenuWidgetImagePreset;

typedef struct {
    u8 pageCount;
    u8 pageViews[4];
} MenuWidgetCompositePagePreset;

typedef char MenuWidgetImageStyleMappingSizeCheck[(sizeof(MenuWidgetImageStyleMapping) == 3) ? 1 : -1];
typedef char MenuWidgetImagePresetSizeCheck[(sizeof(MenuWidgetImagePreset) == 4) ? 1 : -1];
typedef char MenuWidgetCompositePagePresetSizeCheck[(sizeof(MenuWidgetCompositePagePreset) == 5) ? 1 : -1];

typedef struct {
    u8 elementCount;
    u8 reserved01;
    u16 elementIds[2];
} MenuWidgetVisibilityElements2;

typedef struct {
    u8 elementCount;
    u8 reserved01;
    u16 elementIds[4];
} MenuWidgetVisibilityElements4;

typedef struct {
    u8 listImageElementIds[4];
    u8 panelImageElementIds[4];
    MenuWidgetVisibilityElements2 listVisibility0;
    MenuWidgetVisibilityElements2 panelVisibility0;
    MenuWidgetVisibilityElements4 panelVisibility2;
    MenuWidgetVisibilityElements4 listVisibility1;
    MenuWidgetVisibilityElements4 listVisibility2;
    MenuWidgetVisibilityElements4 panelVisibility1;
    MenuWidgetImageStyleMapping imageStyles[9];
    MenuWidgetImagePreset listImagePresets[10];
    MenuWidgetImagePreset panelImagePresets[10];
    MenuWidgetCompositePagePreset compositePages[10];
    u8 reserved[3];
} MenuWidgetDisplayPresetStorage;

typedef char MenuWidgetDisplayPresetStorageSizeCheck[(sizeof(MenuWidgetDisplayPresetStorage) == 0xdc) ? 1 : -1];

extern const MenuWidgetDisplayPresetStorage gMenuWidgetListImageElementIds;
extern const u8 gMenuWidgetPanelImageElementIds[4];
extern const MenuWidgetImageStyleMapping gMenuWidgetImageStyleMappings[9];
extern const MenuWidgetImagePreset gMenuWidgetListImagePresets[10];
extern const MenuWidgetImagePreset gMenuWidgetPanelImagePresets[10];
extern const MenuWidgetCompositePagePreset gMenuWidgetCompositePageCountBase[10];

#endif
