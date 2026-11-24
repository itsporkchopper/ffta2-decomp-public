#include "types.h"

extern void Mem_FreeAny(void *p);

typedef struct { void **tab; } G;
extern G *data_02128b74;

void EfxElementResource_ClearTable(void)
{
    s32 i;
    if (data_02128b74->tab == 0) return;
    i = 1;
    goto cond;
body:
    if (data_02128b74->tab[i] != 0) {
        Mem_FreeAny(data_02128b74->tab[i]);
        data_02128b74->tab[i] = 0;
    }
    i++;
cond:
    if (i < 0x80) goto body;
}
