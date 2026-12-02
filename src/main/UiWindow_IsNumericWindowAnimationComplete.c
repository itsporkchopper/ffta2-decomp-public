#include "types.h"
typedef struct {
    u8 pad[0xbc];
    s32 fbc;
} O;
extern O *UiWindow_FindNumericWindowByKind(s32 windowKind);
BOOL UiWindow_IsNumericWindowAnimationComplete(s32 a)
{
    O *o = UiWindow_FindNumericWindowByKind(a);
    if (o == 0) {
        return 1;
    }
    return o->fbc <= 0;
}
