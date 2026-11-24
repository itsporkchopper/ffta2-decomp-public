#include "types.h"

typedef struct {
    u8 pad[0x9e];
    s16 h9e;
    u8 pad2[2];
    s16 ha2;
    s16 ha4;
    s16 ha6;
    s16 ha8;
} A;

typedef struct {
    u8 pad[0x8a];
    u16 h8a;
    u8 pad2[4];
    u16 *f90;
    u8 pad3[0x1e8 - 0x94];
    A *f1e8;
} O;

u32 ItemSelect_GetSelectedItem(O *o)
{
    A *a;
    s32 idx;

    if (o == 0) return 0;
    a = o->f1e8;
    if (a == 0) return 0;
    if (o->h8a == 0) return 0xffff;
    if (a == 0) {
        idx = 0;
    } else {
        idx = a->h9e * (a->ha6 + a->ha4) + (a->ha8 + a->ha2);
    }
    return o->f90[idx];
}
