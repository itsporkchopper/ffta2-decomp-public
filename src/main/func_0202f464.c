#include "types.h"

typedef struct G { s32 **p; } G;
extern G *data_02128b84;
extern void func_02030454(s32 v);

void func_0202f464(void)
{
    s32 i;
    if (data_02128b84->p == 0) return;
    i = 1;
    goto c;
b:
    if (data_02128b84->p[i] != 0) {
        func_02030454((s32)data_02128b84->p[i]);
        data_02128b84->p[i] = 0;
    }
    i++;
c:
    if (i < 0x80) goto b;
}
