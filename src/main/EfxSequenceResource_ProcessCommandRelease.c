#include "types.h"

extern void EfxSequenceResource_ReleaseCommand(s32, s32);

u8 *EfxSequenceResource_ProcessCommandRelease(u8 *commandBytes)
{
    EfxSequenceResource_ReleaseCommand(commandBytes[1], commandBytes[2]);
    return commandBytes + 3;
}
