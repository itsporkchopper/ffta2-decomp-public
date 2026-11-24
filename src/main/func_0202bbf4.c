#include "types.h"

extern void Mem_FreeAny(void *p);
extern void func_0202bc64(void);

typedef struct { u8 pad0[2]; u8 f2_0 : 1; u8 f2_1 : 1; u8 f2_2 : 1; u8 pad2 : 5; u8 flag : 1; u8 pad1[0x23c]; void *h240; } A;
typedef struct { void *tab; } G;
extern A *gEfxCurrentResourceGroup;
extern G *data_02128b74;

void func_0202bbf4(void)
{
    if (gEfxCurrentResourceGroup->flag) {
        if (!gEfxCurrentResourceGroup->f2_2) {
            if (gEfxCurrentResourceGroup->h240 != 0) {
                Mem_FreeAny(gEfxCurrentResourceGroup->h240);
            }
        }
        gEfxCurrentResourceGroup->h240 = 0;
    } else {
        func_0202bc64();
    }
    Mem_FreeAny(data_02128b74->tab);
}
