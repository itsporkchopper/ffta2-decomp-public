#include "types.h"
extern u32 EfxCommon_StartCachedInstanceSequence(u32, u32);
u32 EfxCommon_StartCachedInstanceSequenceFromByteId(u32 instanceHandle, u32 sequenceId)
{
    return EfxCommon_StartCachedInstanceSequence(instanceHandle, sequenceId & 0xff);
}
