#include "types.h"

typedef struct { s32 m[16]; } M;

void func_02002184(M *m, s32 s, s32 c)
{
    m->m[0] = c;
    m->m[5] = c;
    m->m[1] = s;
    m->m[4] = -s;
    m->m[10] = 0x1000;
    m->m[2] = 0;
    m->m[3] = 0;
    m->m[6] = 0;
    m->m[7] = 0;
    m->m[8] = 0;
    m->m[9] = 0;
    m->m[11] = 0;
    m->m[12] = 0;
    m->m[13] = 0;
    m->m[14] = 0;
    m->m[15] = 0x1000;
}
