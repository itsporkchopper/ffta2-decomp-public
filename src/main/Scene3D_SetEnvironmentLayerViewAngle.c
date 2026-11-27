#include "types.h"
typedef struct { u16 a, b, c; } P;
extern P *Scene3D_GetEnvironmentLayer(u32 k);
BOOL Scene3D_SetEnvironmentLayerViewAngle(u32 k, u16 c)
{
    P *p = Scene3D_GetEnvironmentLayer(k);
    if (p == 0) {
        return 0;
    }
    p->c = c;
    return 1;
}
