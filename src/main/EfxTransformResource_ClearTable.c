#include "types.h"

extern void Mem_FreeAny(void *p);

typedef struct { void **resources; } G;
extern G *data_02128b64;

void EfxTransformResource_ClearTable(void)
{
    s32 i;
    if (data_02128b64->resources == 0) return;
    i = 0;
    goto cond;
body:
    if (data_02128b64->resources[i] != 0) {
        Mem_FreeAny(data_02128b64->resources[i]);
        data_02128b64->resources[i] = 0;
    }
    i++;
cond:
    if (i < 0x20) goto body;
}
