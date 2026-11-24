#include "types.h"

typedef struct {
    u8 resourceIndex, f1, f2, f3, f4, f5, f6, f7, f8;
    u8 f9[1];
    u8 selectorMap[11];
    u8 f15;
    u8 b0 : 1;
    u8 b1 : 1;
    u8 pad17[1];
    u16 h18, h1a, h1c, h1e, h20, h22, h24, h26, h28, h2a;
    void *commandResources[16];
} O;

void EfxSequenceResource_InitDescriptor(O *descriptor)
{
    s32 i;
    descriptor->h18 = 0;
    descriptor->h1a = 0;
    descriptor->h1c = 0;
    descriptor->h1e = 0;
    descriptor->h20 = 0;
    descriptor->h22 = 0;
    descriptor->h24 = 0;
    descriptor->h26 = 0;
    descriptor->h2a = 0;
    descriptor->h28 = 0;
    descriptor->resourceIndex = 0;
    descriptor->f1 = 0;
    descriptor->f2 = 0;
    descriptor->f3 = 0;
    descriptor->f4 = 0;
    descriptor->f5 = 0;
    descriptor->f6 = 0;
    descriptor->f7 = 0;
    descriptor->f8 = 0;
    descriptor->f15 = 1;
    descriptor->b0 = 0;
    descriptor->b1 = 0;
    i = 0;
    goto c1;
b1:
    descriptor->f9[i] = 0;
    i++;
c1:
    if (i < 1) goto b1;
    i = 0;
    goto c2;
b2:
    descriptor->commandResources[i] = 0;
    i++;
c2:
    if (i < 16) goto b2;
}
