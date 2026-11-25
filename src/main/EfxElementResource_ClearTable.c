#include "types.h"

extern void Mem_FreeAny(void *p);

typedef struct { void **tab; } G;
extern G *gEfxCurrentElementResourceTableSlot;

void EfxElementResource_ClearTable(void)
{
    s32 i;
    if (gEfxCurrentElementResourceTableSlot->tab == 0) return;
    i = 1;
    goto cond;
body:
    if (gEfxCurrentElementResourceTableSlot->tab[i] != 0) {
        Mem_FreeAny(gEfxCurrentElementResourceTableSlot->tab[i]);
        gEfxCurrentElementResourceTableSlot->tab[i] = 0;
    }
    i++;
cond:
    if (i < 0x80) goto body;
}
