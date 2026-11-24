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
    u8 pad[0x1e8];
    A *f1e8;
} O;

s32 ItemSelect_GetFirstVisibleIndex(O *o)
{
    A *a;

    if (o == 0) return 0;
    a = o->f1e8;
    if (a == 0) return 0;
    if (a == 0) return 0;
    return a->h9e * a->ha6 + (a->ha8 + a->ha2);
}
