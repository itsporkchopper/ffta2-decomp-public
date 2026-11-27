#include "types.h"

typedef struct B { u8 pad[0x38]; } B;
extern void *gEfxCurrentInstance;
extern void *gEfxCurrentTransformList;
extern void *gEfxCurrentSequenceSlots;
extern void *gEfxCurrentNodeContext;
extern void Efx_ReleaseCurrentTransforms(void);
extern void Efx_ClearCurrentSequenceContexts(void);
extern void Efx_ReleaseCurrentNodes(void);
extern void Mem_FreeAny(B *n);

void Efx_DestroyInstance(B *instance)
{
    if (instance == 0) return;
    gEfxCurrentInstance = instance;
    gEfxCurrentTransformList = (u8 *)instance + 0x38;
    Efx_ReleaseCurrentTransforms();
    gEfxCurrentSequenceSlots = (u8 *)instance + 0x40;
    Efx_ClearCurrentSequenceContexts();
    gEfxCurrentNodeContext = (u8 *)instance + 0x88;
    Efx_ReleaseCurrentNodes();
    Mem_FreeAny(instance);
}
