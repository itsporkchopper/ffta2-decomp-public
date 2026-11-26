#include "types.h"

typedef struct {
    u8 pad[0x80];
    s32 b0 : 1;
    s32 b1 : 1;
    s32 b2 : 1;
    s32 closeFlag : 1;
} MenuWidgetObjectCloseFlagAccess;

s32 MenuWidget_GetObjectCloseFlag(MenuWidgetObjectCloseFlagAccess *object)
{
    if (object != 0) {
        return object->closeFlag;
    }
    return 1;
}
