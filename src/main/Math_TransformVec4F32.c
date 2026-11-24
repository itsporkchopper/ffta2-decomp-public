#include "types.h"

typedef struct {
    u8 pad0[0x94];
    u8 h94[4];
    u32 a98;
    u32 a9c;
    u32 aa0;
    u32 aa4;
    s32 aa8;
    s32 aac;
    s32 ab0;
    s32 ab4;
    s32 ab8;
    s32 abc;
    s32 n : 4;
    u32 f4 : 1;
    u32 f5 : 1;
    u32 f6 : 1;
} S;

extern S gSndPlayers[];

void Math_TransformVec4F32(float *result, float *matrix, float *vector)
{
    float v0, v1, v2, v3;
    v3 = vector[3];
    v0 = vector[0];
    v1 = vector[1];
    v2 = vector[2];
    result[0] = v3 * matrix[12] + (v2 * matrix[8] + (v0 * matrix[0] + v1 * matrix[4]));
    result[1] = v3 * matrix[13] + (v2 * matrix[9] + (v0 * matrix[1] + v1 * matrix[5]));
    result[2] = v3 * matrix[14] + (v2 * matrix[10] + (v0 * matrix[2] + v1 * matrix[6]));
    result[3] = v3 * matrix[15] + (v2 * matrix[11] + (v0 * matrix[3] + v1 * matrix[7]));
}
