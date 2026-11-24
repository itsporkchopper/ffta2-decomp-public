#include "types.h"

typedef struct E { s32 a, b; } E;
typedef struct G { s32 f0, f4, f8; E e[0x20]; } G;
extern G *data_02128b80;

void EfxNode_InitContext(void)
{
    s32 i = 0;
    data_02128b80->f4 = 0;
    data_02128b80->f8 = 0;
    data_02128b80->f0 = 0;
    goto c;
b:
    data_02128b80->e[i].a = -1;
    i++;
c:
    if (i < 0x20) goto b;
}
