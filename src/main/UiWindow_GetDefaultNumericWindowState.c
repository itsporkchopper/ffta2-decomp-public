#include "types.h"
typedef struct {
    u8 pad[0x80];
    s32 f80;
} O;
extern O *data_021316b4[];
s32 UiWindow_GetDefaultNumericWindowState(void)
{
    O *o = data_021316b4[1];
    if (o != 0) {
        return o->f80;
    }
    return 6;
}
