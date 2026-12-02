#include "types.h"
typedef struct {
    u8 pad[0x80];
    s32 f80;
} O;
extern O *UiWindow_FindNumericWindowByKind(s32 windowKind);
s32 UiWindow_GetNumericWindowStateByKind(s32 a)
{
    O *o = UiWindow_FindNumericWindowByKind(a);
    if (o != 0) {
        return o->f80;
    }
    return 6;
}
