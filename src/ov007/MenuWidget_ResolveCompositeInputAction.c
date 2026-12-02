#include "entry_data.h"
#include "menu_widget_kinds.h"

extern u8 gMenuWidgetResourceSource;
extern u32 MenuWidget_GetTypeOneAndTwoStateFilteredEntryCount(void);
extern u32 MenuWidget_IsEntryDispatchAllowed(u32);
extern u32 MenuWidget_IsEntryCancellationAllowed(u32, u32);

u32 MenuWidget_ResolveCompositeInputAction(MenuWidgetCompositeMenu *compositeMenu, u32 isConfirmInput)
{
    MenuMessageImageRecord *messageImageRecord;
    switch (compositeMenu->menuKind) {
    case 0:
        if (gMenuWidgetResourceSource == 0) {
            return 0;
        }
        if (isConfirmInput == 0) {
            return 0x12;
        }
        break;
    case 1:
    case 2:
    case 6:
        if (isConfirmInput == 0) {
            return 0x12;
        }
        if (compositeMenu->entryDeficitCode != 0) {
            return 0x11;
        }
        if (MenuWidget_GetTypeOneAndTwoStateFilteredEntryCount() < 0xf) {
            if (MenuWidget_IsEntryDispatchAllowed(compositeMenu->contentId) != 0) {
                return 2;
            }
            return 3;
        }
        return 0xf;
    case 3:
        if (isConfirmInput != 0) {
            return 0xa;
        }
        return 0x12;
    case 4:
        if (isConfirmInput == 0) {
            return 0x12;
        }
        if (gMenuWidgetResourceSource == 0) {
            if (MenuWidget_IsEntryCancellationAllowed(compositeMenu->contentId, 1) == 0) {
                return 6;
            }
            if (MenuWidget_IsEntryDispatchAllowed(compositeMenu->contentId) != 0) {
                return 4;
            }
            return 5;
        }
        if (MenuWidget_IsEntryDispatchAllowed(compositeMenu->contentId) != 0) {
            return 7;
        }
        return 8;
    case 5:
        if (isConfirmInput == 0) {
            return 0x12;
        }
        if (gMenuWidgetResourceSource == 0) {
            if (MenuWidget_IsEntryCancellationAllowed(compositeMenu->contentId, 1) != 0) {
                return 5;
            }
            break;
        }
        return 9;
    case 7:
        if (gMenuWidgetResourceSource == 0) {
            messageImageRecord = SystemData_GetMenuMessageImageRecord(compositeMenu->contentId);
            if (messageImageRecord == 0) {
                return 0x12;
            }
            if (messageImageRecord->flags.keepsDoneState) {
                return 1;
            }
            if (isConfirmInput != 0) {
                break;
            }
            goto l12;
        }
        if (isConfirmInput != 0) {
            break;
        }
    l12:
        return 0x12;
    case 8:
        if (isConfirmInput != 0) {
            return 0xc;
        }
        return 0x12;
    case 9:
        if (isConfirmInput != 0) {
            return 0xb;
        }
        return 0x12;
    }
    return 0x13;
}
