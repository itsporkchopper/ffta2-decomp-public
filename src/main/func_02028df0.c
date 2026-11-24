#include "types.h"

extern void Mem_FreeAny(void *p);
extern void func_02028e50(void);

typedef struct { u32 f0 : 8; } B;
typedef struct { u8 pad0[3]; u8 flag : 1; u8 pad1[0x240]; void *h244; } A;
typedef struct { void *tab; } G;
extern A *gEfxCurrentResourceGroup;
extern G *data_02128b64;

void func_02028df0(void)
{
    if (gEfxCurrentResourceGroup->flag) {
        if (gEfxCurrentResourceGroup->h244 != 0) {
            Mem_FreeAny(gEfxCurrentResourceGroup->h244);
            gEfxCurrentResourceGroup->h244 = 0;
        }
    } else {
        func_02028e50();
    }
    Mem_FreeAny(data_02128b64->tab);
}
