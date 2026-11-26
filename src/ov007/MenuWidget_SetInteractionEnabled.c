#include "types.h"
typedef struct {
    u8 pad[0x80];
    u32 b0 : 1;
    u32 b1 : 1;
    u32 b2 : 1;
    u32 b3 : 1;
    u32 b4 : 1;
    u32 b5 : 1;
} O;
void MenuWidget_SetInteractionEnabled(O *o, u32 b)
{
    u32 v;
    if (o == 0) return;
    switch (b) {
    default:
        v = 0;
        break;
    case 0:
        v = 1;
        break;
    }
    o->b5 = v;
}
