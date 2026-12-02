#ifndef OBJ_BOUNDS_STORAGE_H
#define OBJ_BOUNDS_STORAGE_H

#include "types.h"

typedef struct {
    s16 x;
    s16 y;
} ObjBoundsPoint;

typedef struct {
    ObjBoundsPoint firstPoint;
    ObjBoundsPoint secondPoint;
} ObjBoundsRecord;

extern ObjBoundsRecord gObjBoundsRectangles[3];
extern ObjBoundsRecord gObjBoundsCenteredRectangles[3];

#endif
