#include "types.h"
extern struct { u32 p[4]; u32 f10; } gDualScreen3D;
void DualScreen3D_SetHBlankLayerSplitMode(u32 a)
{
    gDualScreen3D.f10 = a;
}
