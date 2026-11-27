#include "types.h"
typedef struct {
    u8 pad[0x80];
    u8 b80;
    u8 pad2[0xc8 - 0x81];
    u32 b0 : 1;
    u32 b1 : 1;
    u32 b2 : 1;
    u8 pad3[0xd4 - 0xcc];
    s32 wd4;
    s32 wd8;
} O;
void UiWindow_SetResourceRequestLoopRange(O *o, s32 *p)
{
    if (o == 0) {
        return;
    }
    if (o->b80 != 0x84) {
        return;
    }
    if (p != 0) {
        o->b2 = 1;
        o->wd4 = p[0];
        o->wd8 = p[1];
        return;
    }
    o->b2 = 0;
}
