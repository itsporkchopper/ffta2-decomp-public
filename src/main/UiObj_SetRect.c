#include "types.h"

typedef struct {
    u8 pad[0x1c];
    u16 h1c;
    u16 h1e;
    u16 h20;
    u16 h22;
    u8 pad2[0x6c - 0x24];
    u16 h6c;
    u16 h6e;
} O;

void UiObj_SetRect(O *o, u16 a, u16 b, s32 c, u16 d)
{
    if (o == 0) {
        return;
    }
    o->h1c = a;
    o->h1e = b;
    o->h20 = c;
    o->h22 = d;
    if (o == 0) {
        return;
    }
    o->h6c = c >> 1;
    o->h6e = d >> 1;
}
