#include "types.h"
typedef struct {
    u8 pad[0x80];
    s32 f80;
} O;
extern O *gResourceLoadBufferLoadingMask[];
s32 UiWindow_GetDefaultNumericWindowState(void)
{
    O *o = gResourceLoadBufferLoadingMask[1];
    if (o != 0) {
        return o->f80;
    }
    return 6;
}
