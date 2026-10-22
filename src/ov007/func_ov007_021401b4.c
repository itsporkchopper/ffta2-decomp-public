#include "types.h"

typedef struct { s32 f0 : 1; s32 f1 : 1; } Fl;
typedef struct { u8 pad[0x9c]; Fl fl; } O;

void func_ov007_021401b4(O *o, s32 v)
{
    if (o == 0 || v == o->fl.f0) {
        return;
    }
    o->fl.f0 = v;
}
