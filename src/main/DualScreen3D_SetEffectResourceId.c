#include "types.h"
typedef struct { u16 h0; u16 p2; u32 f4; u32 f8; u32 fc; u32 f10; u32 f14; u32 f18; } G;
extern G gDualScreen3D;
void DualScreen3D_SetEffectResourceId(u16 effectResourceId)
{
    gDualScreen3D.h0 = effectResourceId;
}
