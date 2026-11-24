#include "types.h"
extern struct { u32 p[6]; u32 f18; } gDualScreen3D;
u32 DualScreen3D_IsEnabled(void)
{
    return gDualScreen3D.f18;
}
