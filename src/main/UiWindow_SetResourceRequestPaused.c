#include "types.h"
typedef struct {
    u8 pad[0x80];
    u8 b80;
    u8 pad2[0xc8 - 0x81];
    u32 b0 : 1;
    u32 b1 : 1;
    u32 b2 : 1;
} O;
void UiWindow_SetResourceRequestPaused(O *o, u32 v)
{
    if (o == 0) {
        return;
    }
    if (o->b80 != 0x84) {
        return;
    }
    o->b1 = v;
}
