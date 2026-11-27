#include "types.h"

extern u8 *ItemData_GetRecord(s32);

u32 PartyMenu_SelectItemValidationMessageId(u32 flags, s32 x)
{
    u32 r = 0xffff;
    if (flags & 0x100) {
        switch (ItemData_GetRecord(x)[6]) {
        case 2:
            r = 0xcb22;
            break;
        case 3:
            r = 0xcb23;
            break;
        case 4:
            r = 0xcb24;
            break;
        case 5:
            r = 0xcb25;
            break;
        default:
            if (flags & 0x200) {
                r = 0xcb21;
            } else {
                r = 0xcb20;
            }
            break;
        }
    }
    if (flags & 0x1000) r = 0xcb2e;
    if (flags & 0x20) r = 0xcb2c;
    if (flags & 0x4) r = 0xcb2b;
    if (flags & 0x2000) r = 0xcba2;
    if (flags & 0x4000) r = 0xcba2;
    if (flags & 0x8000) r = 0xcba2;
    if (r == 0xffff) r = 0xcb2d;
    return r;
}
