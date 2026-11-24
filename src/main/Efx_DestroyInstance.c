#include "types.h"

typedef struct B { u8 pad[0x38]; } B;
extern void *gEfxCurrentInstance;
extern void *gEfxCurrentTransformList;
extern void *gEfxCurrentSequenceSlots;
extern void *data_02128b80;
extern void func_02029060(void);
extern void func_02038dc4(void);
extern void func_0202f69c(void);
extern void Mem_FreeAny(B *n);

void Efx_DestroyInstance(B *instance)
{
    if (instance == 0) return;
    gEfxCurrentInstance = instance;
    gEfxCurrentTransformList = (u8 *)instance + 0x38;
    func_02029060();
    gEfxCurrentSequenceSlots = (u8 *)instance + 0x40;
    func_02038dc4();
    data_02128b80 = (u8 *)instance + 0x88;
    func_0202f69c();
    Mem_FreeAny(instance);
}
