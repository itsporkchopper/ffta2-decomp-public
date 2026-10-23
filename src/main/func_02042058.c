#include "types.h"

typedef struct {
    u8 pad0[0xa8];
    s32 aa8;
    s32 aac;
    s32 ab0;
    u8 padb4[0x10];
} S;

extern S data_0212903c[];

S *func_02042058(s32 i)
{
    S *s = &data_0212903c[i];
    s->aa8 = 0x7f000;
    s->ab0 = 0;
    s->aac = 0;
    return s;
}
