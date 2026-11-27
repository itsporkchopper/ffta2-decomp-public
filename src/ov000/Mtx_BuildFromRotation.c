#include "types.h"
extern void Mtx_BuildRotationXYZ();
extern void MTX_Identity44_(void *);
extern void Mtx_RotateY(void *, u32);
extern void Mtx_RotateZ(void *, u32);
extern void Mtx_RotateX(void *, u32);
extern void Mtx_BuildRotationXZY();
extern void Mtx_BuildRotationYXZ();
extern void Mtx_BuildRotationZYX();

void Mtx_BuildFromRotation(u32 *a, void *b, u32 c)
{
    switch (c) {
    case 0:
        Mtx_BuildRotationXYZ(a, b);
        break;
    case 1:
        MTX_Identity44_(b);
        Mtx_RotateY(b, a[1]);
        Mtx_RotateZ(b, a[2]);
        Mtx_RotateX(b, a[0]);
        break;
    case 2:
        MTX_Identity44_(b);
        Mtx_RotateZ(b, a[2]);
        Mtx_RotateX(b, a[0]);
        Mtx_RotateY(b, a[1]);
        break;
    case 3:
        Mtx_BuildRotationXZY(a, b);
        break;
    case 4:
        Mtx_BuildRotationYXZ(a, b);
        break;
    case 5:
        Mtx_BuildRotationZYX(a, b);
        break;
    }
}
