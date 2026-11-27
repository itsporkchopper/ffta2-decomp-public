#include "types.h"

extern u32 MenuWidget_GetTextContentOrder(u32 a);
extern u32 MenuWidget_GetMessageImageOrder(u32 a);
extern u8 *SystemData_GetMenuTextContentRecord(u32 a);
extern u8 *SystemData_GetMenuMessageImageRecord(u32 a);

u32 MenuWidget_GetByteContentSortKey(u32 a, u32 b, u32 c)
{
    u32 r = 0;
    switch (c) {
    case 1:
    case 2:
        if (b == 0) {
            r = MenuWidget_GetTextContentOrder(a);
        } else {
            r = MenuWidget_GetMessageImageOrder(a);
        }
        if (c == 1) {
            r = 0xff - r;
        }
        break;
    case 6:
        if (b == 0) {
            r = SystemData_GetMenuTextContentRecord(a)[0xb];
        } else {
            r = SystemData_GetMenuMessageImageRecord(a)[4];
        }
        break;
    }
    return r;
}
