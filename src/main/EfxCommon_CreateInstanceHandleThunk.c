#include "types.h"
extern u32 EfxCommon_CreateInstanceHandle(u32, u32, u32);
u32 EfxCommon_CreateInstanceHandleThunk(u32 sequenceResourceIndex, u32 drawTransformMatrixAddress, u32 spriteAlphaMultiplierAddress)
{
    return EfxCommon_CreateInstanceHandle(sequenceResourceIndex, drawTransformMatrixAddress, spriteAlphaMultiplierAddress);
}
