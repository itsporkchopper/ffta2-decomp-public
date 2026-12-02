#include "types.h"

extern u32 ResourceLoad_StartWithPayload(u32 descriptors, u32 descriptorCount, u32 receiver, u32 payload);

u32 ResourceLoad_Start(u32 descriptorAddress, u32 descriptorCount, u32 receiver)
{
    return ResourceLoad_StartWithPayload(descriptorAddress, descriptorCount, receiver, 0);
}
