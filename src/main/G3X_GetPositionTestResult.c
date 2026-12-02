#include "types.h"

s32 G3X_GetPositionTestResult(u32 *positionOut, u32 *positionWOut)
{
    vu32 *geometryRegisters = (vu32 *)0x4000600;
    if (geometryRegisters[0] & 1) {
        return -1;
    }
    positionOut[0] = geometryRegisters[8];
    positionOut[1] = geometryRegisters[9];
    positionOut[2] = geometryRegisters[10];
    *positionWOut = geometryRegisters[11];
    return 0;
}
