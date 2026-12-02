#include "menu_widget_display_presets.h"
#include "menu_widget_visibility_preset.h"

// linker-alias: gMenuWidgetPanelImageElementIds gMenuWidgetListImageElementIds 0x4 .rodata
// linker-alias: gMenuWidgetListRowVisibilityGroup0Storage gMenuWidgetListImageElementIds 0x8 .rodata
// linker-alias: gMenuWidgetPanelVisibilityGroupStorage gMenuWidgetListImageElementIds 0xe .rodata
// linker-alias: gMenuWidgetPanelVisibilityGroup2Storage gMenuWidgetListImageElementIds 0x14 .rodata
// linker-alias: gMenuWidgetListRowVisibilityGroup1Storage gMenuWidgetListImageElementIds 0x1e .rodata
// linker-alias: gMenuWidgetListRowVisibilityGroup2Storage gMenuWidgetListImageElementIds 0x28 .rodata
// linker-alias: gMenuWidgetPanelVisibilityGroup1Storage gMenuWidgetListImageElementIds 0x32 .rodata
// linker-alias: gMenuWidgetImageStyleMappings gMenuWidgetListImageElementIds 0x3c .rodata
// linker-alias: gMenuWidgetListImagePresets gMenuWidgetListImageElementIds 0x57 .rodata
// linker-alias: gMenuWidgetPanelImagePresets gMenuWidgetListImageElementIds 0x7f .rodata
// linker-alias: gMenuWidgetCompositePageCountBase gMenuWidgetListImageElementIds 0xa7 .rodata
// linker-alias: gMenuWidgetCompositePageRecordSuffixStorageUnreferencedStorage gMenuWidgetListImageElementIds 0xd9 .rodata
// linker-alias: gMenuWidgetCompositePageRecordSuffixStorage gMenuWidgetListImageElementIds 0xa8 .rodata
const MenuWidgetDisplayPresetStorage gMenuWidgetListImageElementIds = {
    { 11, 12, 13, 14 }, /* listImageElementIds */
    { 0x2c, 0x2d, 0x3d, 0x2e }, /* panelImageElementIds */
    { 2, 0, { 8, 9 } }, /* listVisibility0 */
    { 2, 0, { 0x31, 0x32 } }, /* panelVisibility0 */
    { 4, 0, { 0x34, 0x35, 0x36, 0x37 } }, /* panelVisibility2 */
    { 4, 0, { 6, 11, 12, 13 } }, /* listVisibility1 */
    { 4, 0, { 15, 16, 17, 18 } }, /* listVisibility2 */
    { 4, 0, { 0x3c, 0x39, 0x3a, 0x3b } }, /* panelVisibility1 */
    /* imageStyles */
    {
        { 1, 0x33, 5 },
        { 2, 0x34, 4 },
        { 3, 0x35, 5 },
        { 4, 0x36, 4 },
        { 5, 0x37, 6 },
        { 6, 0x38, 6 },
        { 7, 0x39, 4 },
        { 8, 0x3a, 7 },
        { 9, 0x3b, 4 },
    },
    /* listImagePresets */
    {
        { { 2, 0xff, 0xff, 0xff } },
        { { 3, 0xfe, 0xfe, 12 } },
        { { 3, 0xfe, 0xfe, 12 } },
        { { 3, 0xfe, 0xfe, 12 } },
        { { 3, 0xfe, 0xfe, 0xff } },
        { { 3, 0xfe, 0xfe, 0xff } },
        { { 31, 0xfe, 0xfe, 0x46 } },
        { { 22, 0xff, 0xff, 0xff } },
        { { 3, 0xfe, 0xfe, 12 } },
        { { 3, 0xfe, 0xfe, 12 } },
    },
    /* panelImagePresets */
    {
        { { 2, 0xff, 0xff, 0xff } },
        { { 0, 0xfe, 0xfe, 12 } },
        { { 28, 0xfe, 0xfe, 12 } },
        { { 1, 0xfe, 0xfe, 12 } },
        { { 29, 0xfe, 0xfe, 12 } },
        { { 30, 0xfe, 0xfe, 12 } },
        { { 31, 0xfe, 0xfe, 0x46 } },
        { { 22, 0xff, 0xff, 0xff } },
        { { 3, 0xfe, 0xfe, 12 } },
        { { 3, 0xfe, 0xfe, 12 } },
    },
    /* compositePages */
    {
        { 1, { 0, 0, 0, 0 } },
        { 4, { 0, 1, 2, 3 } },
        { 4, { 0, 1, 2, 3 } },
        { 4, { 0, 1, 2, 3 } },
        { 4, { 0, 1, 2, 3 } },
        { 4, { 0, 1, 2, 3 } },
        { 4, { 0, 1, 2, 3 } },
        { 1, { 0, 0, 0, 0 } },
        { 4, { 0, 1, 2, 3 } },
        { 4, { 0, 1, 2, 3 } },
    },
    { 0 }, /* reserved */
};

const MenuWidgetVisibilityPreset gMenuWidgetListRowVisibilityPresets[10] = {
    {{ { 0, (const u8 *)&gMenuWidgetListImageElementIds.listVisibility0 }, { 0, (const u8 *)&gMenuWidgetListImageElementIds.listVisibility1 }, { 0, (const u8 *)&gMenuWidgetListImageElementIds.listVisibility2 } }},
    {{ { 1, (const u8 *)&gMenuWidgetListImageElementIds.listVisibility0 }, { 1, (const u8 *)&gMenuWidgetListImageElementIds.listVisibility1 }, { 1, (const u8 *)&gMenuWidgetListImageElementIds.listVisibility2 } }},
    {{ { 1, (const u8 *)&gMenuWidgetListImageElementIds.listVisibility0 }, { 1, (const u8 *)&gMenuWidgetListImageElementIds.listVisibility1 }, { 1, (const u8 *)&gMenuWidgetListImageElementIds.listVisibility2 } }},
    {{ { 1, (const u8 *)&gMenuWidgetListImageElementIds.listVisibility0 }, { 1, (const u8 *)&gMenuWidgetListImageElementIds.listVisibility1 }, { 1, (const u8 *)&gMenuWidgetListImageElementIds.listVisibility2 } }},
    {{ { 1, (const u8 *)&gMenuWidgetListImageElementIds.listVisibility0 }, { 1, (const u8 *)&gMenuWidgetListImageElementIds.listVisibility1 }, { 0, (const u8 *)&gMenuWidgetListImageElementIds.listVisibility2 } }},
    {{ { 1, (const u8 *)&gMenuWidgetListImageElementIds.listVisibility0 }, { 1, (const u8 *)&gMenuWidgetListImageElementIds.listVisibility1 }, { 0, (const u8 *)&gMenuWidgetListImageElementIds.listVisibility2 } }},
    {{ { 1, (const u8 *)&gMenuWidgetListImageElementIds.listVisibility0 }, { 1, (const u8 *)&gMenuWidgetListImageElementIds.listVisibility1 }, { 1, (const u8 *)&gMenuWidgetListImageElementIds.listVisibility2 } }},
    {{ { 0, (const u8 *)&gMenuWidgetListImageElementIds.listVisibility0 }, { 0, (const u8 *)&gMenuWidgetListImageElementIds.listVisibility1 }, { 0, (const u8 *)&gMenuWidgetListImageElementIds.listVisibility2 } }},
    {{ { 1, (const u8 *)&gMenuWidgetListImageElementIds.listVisibility0 }, { 1, (const u8 *)&gMenuWidgetListImageElementIds.listVisibility1 }, { 1, (const u8 *)&gMenuWidgetListImageElementIds.listVisibility2 } }},
    {{ { 1, (const u8 *)&gMenuWidgetListImageElementIds.listVisibility0 }, { 1, (const u8 *)&gMenuWidgetListImageElementIds.listVisibility1 }, { 1, (const u8 *)&gMenuWidgetListImageElementIds.listVisibility2 } }},
};

const MenuWidgetVisibilityPreset gMenuWidgetPanelVisibilityPresets[10] = {
    {{ { 0, (const u8 *)&gMenuWidgetListImageElementIds.panelVisibility0 }, { 0, (const u8 *)&gMenuWidgetListImageElementIds.panelVisibility1 }, { 0, (const u8 *)&gMenuWidgetListImageElementIds.panelVisibility2 } }},
    {{ { 1, (const u8 *)&gMenuWidgetListImageElementIds.panelVisibility0 }, { 1, (const u8 *)&gMenuWidgetListImageElementIds.panelVisibility1 }, { 1, (const u8 *)&gMenuWidgetListImageElementIds.panelVisibility2 } }},
    {{ { 1, (const u8 *)&gMenuWidgetListImageElementIds.panelVisibility0 }, { 1, (const u8 *)&gMenuWidgetListImageElementIds.panelVisibility1 }, { 1, (const u8 *)&gMenuWidgetListImageElementIds.panelVisibility2 } }},
    {{ { 1, (const u8 *)&gMenuWidgetListImageElementIds.panelVisibility0 }, { 1, (const u8 *)&gMenuWidgetListImageElementIds.panelVisibility1 }, { 1, (const u8 *)&gMenuWidgetListImageElementIds.panelVisibility2 } }},
    {{ { 1, (const u8 *)&gMenuWidgetListImageElementIds.panelVisibility0 }, { 1, (const u8 *)&gMenuWidgetListImageElementIds.panelVisibility1 }, { 0, (const u8 *)&gMenuWidgetListImageElementIds.panelVisibility2 } }},
    {{ { 1, (const u8 *)&gMenuWidgetListImageElementIds.panelVisibility0 }, { 1, (const u8 *)&gMenuWidgetListImageElementIds.panelVisibility1 }, { 0, (const u8 *)&gMenuWidgetListImageElementIds.panelVisibility2 } }},
    {{ { 1, (const u8 *)&gMenuWidgetListImageElementIds.panelVisibility0 }, { 1, (const u8 *)&gMenuWidgetListImageElementIds.panelVisibility1 }, { 1, (const u8 *)&gMenuWidgetListImageElementIds.panelVisibility2 } }},
    {{ { 0, (const u8 *)&gMenuWidgetListImageElementIds.panelVisibility0 }, { 0, (const u8 *)&gMenuWidgetListImageElementIds.panelVisibility1 }, { 0, (const u8 *)&gMenuWidgetListImageElementIds.panelVisibility2 } }},
    {{ { 1, (const u8 *)&gMenuWidgetListImageElementIds.panelVisibility0 }, { 1, (const u8 *)&gMenuWidgetListImageElementIds.panelVisibility1 }, { 1, (const u8 *)&gMenuWidgetListImageElementIds.panelVisibility2 } }},
    {{ { 1, (const u8 *)&gMenuWidgetListImageElementIds.panelVisibility0 }, { 1, (const u8 *)&gMenuWidgetListImageElementIds.panelVisibility1 }, { 1, (const u8 *)&gMenuWidgetListImageElementIds.panelVisibility2 } }},
};
