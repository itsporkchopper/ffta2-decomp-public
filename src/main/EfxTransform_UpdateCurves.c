#include "types.h"

typedef struct EfxTransformCurveVectorCarrier { s32 x, y, z, w; } EfxTransformCurveVectorCarrier;
typedef struct EfxTransformCurveResourceView { u8 pad[0x9f]; u8 orientationMode; u8 pad2[2]; u16 curvePositionOffset; u16 curvePositionLimit; } EfxTransformCurveResourceView;
typedef struct EfxTransformCurveStateView {
    u8 pad0[0x80];
    EfxTransformCurveVectorCarrier position;
    EfxTransformCurveVectorCarrier rotation;
    u8 pada0[0x10];
    EfxTransformCurveVectorCarrier scale;
    EfxTransformCurveVectorCarrier previousPosition;
    s32 basisReferenceX;
    s32 basisReferenceY;
    s32 basisReferenceZ;
    u8 padc[4];
    EfxTransformCurveResourceView *resource;
    u8 pade4[8];
    s32 positionFx12;
    s32 positionWhole;
    u8 padf4[5];
    u8 curvesUpdated : 1;
} EfxTransformCurveStateView;
extern void Curve_EvaluateVector(EfxTransformCurveVectorCarrier *vectorOut, void *descriptor, s32 curvePosition);

u32 EfxTransform_UpdateCurves(EfxTransformCurveStateView *transform, s32 positionDeltaFx12)
{
    EfxTransformCurveVectorCarrier trackedPosition;
    EfxTransformCurveVectorCarrier position;
    EfxTransformCurveVectorCarrier rotation;
    EfxTransformCurveVectorCarrier scale;
    EfxTransformCurveResourceView *resource;
    s32 t;
    s32 h;
    transform->positionFx12 = (transform->positionFx12 + positionDeltaFx12) & 0x7fffffff;
    transform->positionWhole = transform->positionFx12 >> 12;
    transform->positionWhole -= transform->resource->curvePositionOffset;
    resource = transform->resource;
    if (resource->curvePositionLimit != 0) {
        if ((u32)transform->positionWhole > resource->curvePositionLimit) return 0;
    }
    if (resource->orientationMode != 0) {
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
            transform->basisReferenceX = 0;
            transform->basisReferenceY = 0x1000;
            transform->basisReferenceZ = 0;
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
