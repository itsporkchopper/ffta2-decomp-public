#include "efx_sequence_resource.h"

EfxCommandResource *EfxSequenceResource_GetOrCreateCommand(s32 resourceIndex, s32 commandIndex)
{
    EfxSequenceResourceDescriptor *descriptor = EfxSequenceResource_GetOrCreate(resourceIndex);
    if (descriptor == 0) return 0;
    return EfxCommandResource_GetOrCreate(descriptor, commandIndex);
}
