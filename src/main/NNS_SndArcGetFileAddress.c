#include "types.h"
typedef struct E { u32 a[4]; } E;
typedef struct T { u8 pad[8]; u32 n; E e[1]; } T;
typedef struct H { u8 pad[0x84]; T *f84; } H;
extern H *data_02124d70;
u32 NNS_SndArcGetFileAddress(u32 idx)
{
    T *t = data_02124d70->f84;
    if (idx >= t->n) return 0;
    return t->e[idx].a[2];
}
