#include "types.h"

typedef struct {
    u8 pad0[0x10];
    u8 b10;
    u8 b11;
    u8 b12;
    u8 b13;
    u8 pad14[8];
    u32 f1c_0 : 1;
    u32 f1c_1 : 1;
    u32 f1c_2 : 1;
    u32 f1c_3 : 1;
} E;

typedef struct {
    u32 f0;
    E *e;
    u8 pad8[0xc];
    u16 h14;
} O;

void UiText_MarkUpload(O *o)
{
    E *e = o->e;
    if (e->f1c_1 == 0) {
        o->h14 = 1;
    }
    o->h14 = o->h14 | (1 << e->b12);
}
