#include "types.h"
typedef struct E { u32 a[4]; } E;
typedef struct T { u8 pad[0xc]; E e[1]; } T;
typedef struct H { u8 pad[0x84]; T *f84; } H;
extern H *data_02124d70;
void NNS_SndArcSetFileAddress(u32 idx, u32 v)
{
    data_02124d70->f84->e[idx].a[2] = v;
}
