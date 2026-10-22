#include "types.h"

typedef struct {
    u8 pad[0x18];
    u32 f18[1];
} P;

typedef struct {
    u16 flag;
    u16 pad;
    P *p;
} G;

extern G data_ov013_0213f5c0;

void func_ov013_02136030(s32 a, u32 b)
{
    data_ov013_0213f5c0.p->f18[a] = b;
}
