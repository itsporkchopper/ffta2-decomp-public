#include "types.h"
typedef struct { u16 h0; u16 p2; u32 f4; u32 f8; u32 fc; u32 f10; u32 f14; u32 f18; } G;
extern G gDualScreen3D;
BOOL DualScreen3D_GetSwapParity(void)
{
    return (gDualScreen3D.f14 & 1) != 0;
}
