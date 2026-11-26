#include "types.h"

extern void EfxSequenceResource_Release(s32);

u8 *EfxSequenceResource_ProcessReleaseCommand(u8 *commandBytes)
{
    EfxSequenceResource_Release(commandBytes[1]);
    return commandBytes + 2;
}
