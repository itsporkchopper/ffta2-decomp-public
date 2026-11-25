#include "types.h"

extern void Mem_FreeAny(void *p);
extern void EfxElementResource_ClearTable(void);

typedef struct { u8 pad0[2]; u8 f2_0 : 1; u8 f2_1 : 1; u8 f2_2 : 1; u8 pad2 : 5; u8 flag : 1; u8 pad1[0x23c]; void *h240; } A;
typedef struct { void *tab; } G;
extern A *gEfxCurrentResourceGroup;
extern G *gEfxCurrentElementResourceTableSlot;

void EfxElementResource_ReleaseTable(void)
{
    if (gEfxCurrentResourceGroup->flag) {
        if (!gEfxCurrentResourceGroup->f2_2) {
            if (gEfxCurrentResourceGroup->h240 != 0) {
                Mem_FreeAny(gEfxCurrentResourceGroup->h240);
            }
        }
        gEfxCurrentResourceGroup->h240 = 0;
    } else {
        EfxElementResource_ClearTable();
    }
    Mem_FreeAny(gEfxCurrentElementResourceTableSlot->tab);
}
