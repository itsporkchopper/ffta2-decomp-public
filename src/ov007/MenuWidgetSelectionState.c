#include "menu_widget_kinds.h"

typedef struct {
    u8 resourceSource;
    u8 variantSelector;
    u16 reserved02;
    u32 entryRequiredAmountAdjustmentEnabled;
    MenuWidgetListSelectionHost *listSelectionHost;
    MenuWidgetCompositeMenu *compositeMenu;
} MenuWidgetSelectionState;
SYSTEM_DATA_ASSERT_SIZE(MenuWidgetSelectionState, 0x10);

// linker-alias: gMenuWidgetVariantSelector gMenuWidgetResourceSource 1 .bss
// linker-alias: gMenuWidgetVariantSelectorUnreferencedStorage gMenuWidgetResourceSource 2 .bss
// linker-alias: gMenuWidgetEntryRequiredAmountAdjustmentEnabled gMenuWidgetResourceSource 4 .bss
// linker-alias: gMenuWidgetListSelectionHost gMenuWidgetResourceSource 8 .bss
// linker-alias: gMenuWidgetCompositeMenuPointer gMenuWidgetResourceSource 12 .bss
MenuWidgetSelectionState gMenuWidgetResourceSource;
