#include "efx_sequence_resource.h"

void EfxSequenceResource_ReleaseCommand(s32 resourceIndex, s32 commandIndex)
{
    if (gEfxCurrentSequenceResourceTable->descriptors[resourceIndex] == 0) return;
    EfxCommandResource_Release(gEfxCurrentSequenceResourceTable->descriptors[resourceIndex], commandIndex);
}
