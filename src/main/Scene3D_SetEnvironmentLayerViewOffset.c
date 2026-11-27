#include "types.h"
typedef struct { u16 a, b; } P;
extern P *Scene3D_GetEnvironmentLayer(u32 k);
BOOL Scene3D_SetEnvironmentLayerViewOffset(u32 k, u16 a, u16 b)
{
    P *p = Scene3D_GetEnvironmentLayer(k);
    if (p == 0) {
        return 0;
    }
    p->a = a;
    p->b = b;
    return 1;
}
