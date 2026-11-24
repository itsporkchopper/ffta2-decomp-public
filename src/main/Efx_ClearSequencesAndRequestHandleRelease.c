#include "types.h"

extern struct { u8 pad[0x28]; void *a[4]; } *gEfxCurrentInstance;
extern void Efx_ClearSequenceContexts(void);
extern void func_0202532c(void *);

void Efx_ClearSequencesAndRequestHandleRelease(void)
{
    s32 i;
    s32 z;
    Efx_ClearSequenceContexts();
    i = 0;
    z = i;
    goto cond;
body:
    if (gEfxCurrentInstance->a[i] != 0) {
        func_0202532c(gEfxCurrentInstance->a[i]);
        gEfxCurrentInstance->a[i] = (void *)z;
    }
    i++;
cond:
    if (i < 4) goto body;
}
