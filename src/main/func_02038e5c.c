#include "types.h"

typedef struct { void *a[16]; u32 f40; u32 f44; } H;
extern H *data_02128f30;
extern void func_0203965c(void *);
extern void Mem_FreeAny(void *);

void func_02038e5c(void)
{
    s32 i = 0;
    s32 z = i;
    goto cond;
body:
    if (data_02128f30->a[i] != 0) {
        func_0203965c(data_02128f30->a[i]);
        Mem_FreeAny(data_02128f30->a[i]);
        data_02128f30->a[i] = (void *)z;
    }
    i++;
cond:
    if (i < 0x10) goto body;
}
