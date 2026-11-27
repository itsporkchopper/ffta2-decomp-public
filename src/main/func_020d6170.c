#include "types.h"
typedef struct { u32 a, b, c; } P;
extern P *Scene3D_GetEnvironmentLayer(u32 k);
void func_020d6170(u32 k, u32 c)
{
    P *p = Scene3D_GetEnvironmentLayer(k);
    if (p != 0) {
        p->c = c;
    }
}
