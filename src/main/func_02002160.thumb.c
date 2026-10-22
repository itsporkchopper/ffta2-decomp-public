#include "types.h"

typedef struct { s32 m[16]; } M;

void func_02002160(M *m, s32 s, s32 c)
{
    m->m[0] = c;
    m->m[10] = c;
    m->m[8] = s;
    m->m[2] = -s;
    m->m[5] = 0x1000;
    m->m[1] = 0;
    m->m[3] = 0;
    m->m[4] = 0;
    m->m[6] = 0;
    m->m[7] = 0;
    m->m[9] = 0;
    m->m[11] = 0;
    m->m[12] = 0;
    m->m[13] = 0;
    m->m[14] = 0;
    m->m[15] = 0x1000;
}
