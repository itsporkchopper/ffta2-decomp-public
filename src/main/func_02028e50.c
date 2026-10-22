#include "types.h"

extern void func_02030454(void *p);

typedef struct { void **tab; } G;
extern G *data_02128b64;

void func_02028e50(void)
{
    s32 i;
    if (data_02128b64->tab == 0) return;
    i = 0;
    goto cond;
body:
    if (data_02128b64->tab[i] != 0) {
        func_02030454(data_02128b64->tab[i]);
        data_02128b64->tab[i] = 0;
    }
    i++;
cond:
    if (i < 0x20) goto body;
}
