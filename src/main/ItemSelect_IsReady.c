#include "types.h"

typedef struct {
    u8 pad[0x80];
    s32 ready : 1;
    s32 closeRequested : 1;
    s32 closeRequestLatched : 1;
    s32 closed : 1;
} ItemSelectSignedLifecyclePrefixView;

s32 ItemSelect_IsReady(ItemSelectSignedLifecyclePrefixView *window)
{
    if (window != 0) return window->ready;
    return 1;
}
