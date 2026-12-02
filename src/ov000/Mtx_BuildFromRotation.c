#include "types.h"
extern void Mtx_BuildRotationXYZ();
extern void MTX_Identity44_(void *);
extern void Mtx_RotateY(void *, u32);
extern void Mtx_RotateZ(void *, u32);
extern void Mtx_RotateX(void *, u32);
extern void Mtx_BuildRotationXZY();
extern void Mtx_BuildRotationYXZ();
extern void Mtx_BuildRotationZYX();

void Mtx_BuildFromRotation(u32 *rotationAngles, void *matrix, u32 rotationOrder)
{
    switch (rotationOrder) {
    case 0:
        Mtx_BuildRotationXYZ(rotationAngles, matrix);
        break;
    case 1:
        MTX_Identity44_(matrix);
        Mtx_RotateY(matrix, rotationAngles[1]);
        Mtx_RotateZ(matrix, rotationAngles[2]);
        Mtx_RotateX(matrix, rotationAngles[0]);
        break;
    case 2:
        MTX_Identity44_(matrix);
        Mtx_RotateZ(matrix, rotationAngles[2]);
        Mtx_RotateX(matrix, rotationAngles[0]);
        Mtx_RotateY(matrix, rotationAngles[1]);
        break;
    case 3:
        Mtx_BuildRotationXZY(rotationAngles, matrix);
        break;
    case 4:
        Mtx_BuildRotationYXZ(rotationAngles, matrix);
        break;
    case 5:
        Mtx_BuildRotationZYX(rotationAngles, matrix);
        break;
    }
}
