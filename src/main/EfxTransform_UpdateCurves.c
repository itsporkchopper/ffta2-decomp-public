#include "types.h"

typedef struct V { s32 x, y, z, w; } V;
typedef struct K { u8 pad[0x9f]; u8 b9f; u8 pad2[2]; u16 ha2; u16 ha4; } K;
typedef struct O {
    u8 pad0[0x80];
    V position;
    V rotation;
    u8 pada0[0x10];
    V scale;
    V previousPosition;
    s32 d0;
    s32 d4;
    s32 d8;
    u8 padc[4];
    K *resource;
    u8 pade4[8];
    s32 positionFx12;
    s32 positionWhole;
    u8 padf4[5];
    u8 curvesUpdated : 1;
} O;
extern void Curve_EvaluateVector(V *out, void *k, s32 n);

u32 EfxTransform_UpdateCurves(O *transform, s32 delta)
{
    V trackedPosition;
    V position;
    V rotation;
    V scale;
    K *resource;
    s32 t;
    s32 h;
    transform->positionFx12 = (transform->positionFx12 + delta) & 0x7fffffff;
    transform->positionWhole = transform->positionFx12 >> 12;
    transform->positionWhole -= transform->resource->ha2;
    resource = transform->resource;
    if (resource->ha4 != 0) {
        if ((u32)transform->positionWhole > resource->ha4) return 0;
    }
    if (resource->b9f != 0) {
        Curve_EvaluateVector(&trackedPosition, resource, transform->positionWhole);
        if (transform->positionWhole != 0) {
            if (trackedPosition.x == transform->position.x && trackedPosition.y == transform->position.y && trackedPosition.z == transform->position.z) {
            } else {
                transform->previousPosition = transform->position;
                transform->position = trackedPosition;
            }
        } else {
            transform->position = trackedPosition;
            transform->previousPosition = trackedPosition;
            transform->d0 = 0;
            transform->d4 = 0x1000;
            transform->d8 = 0;
        }
    } else {
        Curve_EvaluateVector(&position, resource, transform->positionWhole);
        transform->position = position;
    }
    Curve_EvaluateVector(&rotation, (u8 *)transform->resource + 0x34, transform->positionWhole);
    transform->rotation = rotation;
    Curve_EvaluateVector(&scale, (u8 *)transform->resource + 0x68, transform->positionWhole);
    transform->scale = scale;
    transform->curvesUpdated = 1;
    return 1;
}
