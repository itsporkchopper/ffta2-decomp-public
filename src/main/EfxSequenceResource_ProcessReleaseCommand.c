#include "efx_sequence_resource.h"

u8 *EfxSequenceResource_ProcessReleaseCommand(u8 *commandBytes)
{
    EfxSequenceResource_Release(commandBytes[1]);
    return commandBytes + 2;
}
