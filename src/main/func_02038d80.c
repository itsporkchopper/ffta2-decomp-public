#include "types.h"

typedef struct { void *a[16]; u32 f40; u32 f44; } H;
extern H *data_02128f30;

void func_02038d80(void)
{
    s32 i = 0;
    s32 z = i;
    goto cond;
body:
    data_02128f30->a[i] = (void *)z;
    i++;
cond:
    if (i < 0x10) goto body;
    data_02128f30->f40 = 0;
    data_02128f30->f44 = 0;
}
