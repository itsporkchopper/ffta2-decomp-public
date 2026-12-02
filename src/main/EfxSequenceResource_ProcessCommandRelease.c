#include "efx_sequence_resource.h"

u8 *EfxSequenceResource_ProcessCommandRelease(u8 *commandBytes)
{
    EfxSequenceResource_ReleaseCommand(commandBytes[1], commandBytes[2]);
    return commandBytes + 3;
}
