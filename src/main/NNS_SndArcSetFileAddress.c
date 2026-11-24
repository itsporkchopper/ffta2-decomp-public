#include "types.h"
typedef struct E { u32 a[4]; } E;
typedef struct T { u8 pad[0xc]; E e[1]; } T;
typedef struct H { u8 pad[0x84]; T *f84; } H;
extern H *gNnsCurrentSoundArchive;
void NNS_SndArcSetFileAddress(u32 idx, u32 v)
{
    gNnsCurrentSoundArchive->f84->e[idx].a[2] = v;
}
