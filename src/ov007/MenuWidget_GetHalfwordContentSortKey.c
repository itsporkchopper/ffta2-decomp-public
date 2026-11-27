#include "types.h"

extern u8 *SystemData_GetMenuEntryDefinition(void);
extern u32 MenuWidget_GetSavedEntryStateOrder(u32 a);
extern u32 MenuWidget_GetSavedEntryDisplayValue(u32 a);

s32 MenuWidget_GetHalfwordContentSortKey(u32 a, u32 b, u32 c)
{
    s32 r = 0;
    u8 *p = SystemData_GetMenuEntryDefinition();
    switch (c) {
    case 1:
        r = 0xff - MenuWidget_GetSavedEntryStateOrder(a);
        switch (p[0]) {
        case 1:
            r = -2;
            break;
        case 4:
            r = -1;
            break;
        }
        break;
    case 3:
        switch (b) {
        case 1:
        case 2:
        case 6:
            r = p[0x10];
            break;
        default:
            r = MenuWidget_GetSavedEntryDisplayValue(a);
            break;
        }
        break;
    case 4:
        r = p[2];
        break;
    case 5:
        r = p[0x13];
        break;
    }
    return r;
}
