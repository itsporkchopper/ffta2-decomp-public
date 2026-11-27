#include "types.h"

typedef struct { u8 pad[5]; u8 f5_0 : 6; u8 f5_6 : 1; } Q;

extern u8 data_ov007_02142970;
extern u32 MenuWidget_GetTypeOneAndTwoStateFilteredEntryCount(void);
extern u32 MenuWidget_IsEntryDispatchAllowed(u32);
extern u32 MenuWidget_IsEntryCancellationAllowed(u32, u32);
extern Q *SystemData_GetMenuMessageImageRecord(u32);

u32 MenuWidget_ResolveCompositeInputAction(u8 *o, u32 r4)
{
    Q *q;
    switch (o[0x84]) {
    case 0:
        if (data_ov007_02142970 == 0) {
            return 0;
        }
        if (r4 == 0) {
            return 0x12;
        }
        break;
    case 1:
    case 2:
    case 6:
        if (r4 == 0) {
            return 0x12;
        }
        if (o[0xd0] != 0) {
            return 0x11;
        }
        if (MenuWidget_GetTypeOneAndTwoStateFilteredEntryCount() < 0xf) {
            if (MenuWidget_IsEntryDispatchAllowed(*(u16 *)(o + 0x86)) != 0) {
                return 2;
            }
            return 3;
        }
        return 0xf;
    case 3:
        if (r4 != 0) {
            return 0xa;
        }
        return 0x12;
    case 4:
        if (r4 == 0) {
            return 0x12;
        }
        if (data_ov007_02142970 == 0) {
            if (MenuWidget_IsEntryCancellationAllowed(*(u16 *)(o + 0x86), 1) == 0) {
                return 6;
            }
            if (MenuWidget_IsEntryDispatchAllowed(*(u16 *)(o + 0x86)) != 0) {
                return 4;
            }
            return 5;
        }
        if (MenuWidget_IsEntryDispatchAllowed(*(u16 *)(o + 0x86)) != 0) {
            return 7;
        }
        return 8;
    case 5:
        if (r4 == 0) {
            return 0x12;
        }
        if (data_ov007_02142970 == 0) {
            if (MenuWidget_IsEntryCancellationAllowed(*(u16 *)(o + 0x86), 1) != 0) {
                return 5;
            }
            break;
        }
        return 9;
    case 7:
        if (data_ov007_02142970 == 0) {
            q = SystemData_GetMenuMessageImageRecord(*(u16 *)(o + 0x86));
            if (q == 0) {
                return 0x12;
            }
            if (q->f5_6) {
                return 1;
            }
            if (r4 != 0) {
                break;
            }
            goto l12;
        }
        if (r4 != 0) {
            break;
        }
    l12:
        return 0x12;
    case 8:
        if (r4 != 0) {
            return 0xc;
        }
        return 0x12;
    case 9:
        if (r4 != 0) {
            return 0xb;
        }
        return 0x12;
    }
    return 0x13;
}
