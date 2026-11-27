#include "types.h"

typedef struct { u8 pad[5]; u8 f5_0 : 6; u8 f5_6 : 1; } MenuCompositeInputMessageImageRecordView;

extern u8 gMenuWidgetResourceSource;
extern u32 MenuWidget_GetTypeOneAndTwoStateFilteredEntryCount(void);
extern u32 MenuWidget_IsEntryDispatchAllowed(u32);
extern u32 MenuWidget_IsEntryCancellationAllowed(u32, u32);
extern MenuCompositeInputMessageImageRecordView *SystemData_GetMenuMessageImageRecord(u32);

u32 MenuWidget_ResolveCompositeInputAction(u8 *compositeMenu, u32 isConfirmInput)
{
    MenuCompositeInputMessageImageRecordView *messageImageRecord;
    switch (compositeMenu[0x84]) {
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
        if (compositeMenu[0xd0] != 0) {
            return 0x11;
        }
        if (MenuWidget_GetTypeOneAndTwoStateFilteredEntryCount() < 0xf) {
            if (MenuWidget_IsEntryDispatchAllowed(*(u16 *)(compositeMenu + 0x86)) != 0) {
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
            if (MenuWidget_IsEntryCancellationAllowed(*(u16 *)(compositeMenu + 0x86), 1) == 0) {
                return 6;
            }
            if (MenuWidget_IsEntryDispatchAllowed(*(u16 *)(compositeMenu + 0x86)) != 0) {
                return 4;
            }
            return 5;
        }
        if (MenuWidget_IsEntryDispatchAllowed(*(u16 *)(compositeMenu + 0x86)) != 0) {
            return 7;
        }
        return 8;
    case 5:
        if (isConfirmInput == 0) {
            return 0x12;
        }
        if (gMenuWidgetResourceSource == 0) {
            if (MenuWidget_IsEntryCancellationAllowed(*(u16 *)(compositeMenu + 0x86), 1) != 0) {
                return 5;
            }
            break;
        }
        return 9;
    case 7:
        if (gMenuWidgetResourceSource == 0) {
            messageImageRecord = SystemData_GetMenuMessageImageRecord(*(u16 *)(compositeMenu + 0x86));
            if (messageImageRecord == 0) {
                return 0x12;
            }
            if (messageImageRecord->f5_6) {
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
