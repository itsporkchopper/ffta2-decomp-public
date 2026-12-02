#ifndef FFTA2_CURRENT_TRANSFORM_MATRIX_STORAGE_H
#define FFTA2_CURRENT_TRANSFORM_MATRIX_STORAGE_H

#include "types.h"

typedef struct {
    fx32 post[4][4];
    fx32 current[4][4];
} CurrentTransformMatrixStorage;

typedef char CurrentTransformMatrixStorageSizeCheck[(sizeof(CurrentTransformMatrixStorage) == 0x80) ? 1 : -1];

extern CurrentTransformMatrixStorage gCurrentTransformPostMatrix;

#endif
