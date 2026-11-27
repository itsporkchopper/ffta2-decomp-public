#include "types.h"
typedef struct {
    u8 pad[0xbc];
    s32 fbc;
} O;
extern O *data_021316b4[];
BOOL UiWindow_IsDefaultNumberAnimationComplete(void)
{
    O *o = data_021316b4[1];
    if (o == 0) {
        return 1;
    }
    return o->fbc <= 0;
}
