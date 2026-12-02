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
    float vectorX, vectorY, vectorZ, vectorW;
    vectorW = vector[3];
    vectorX = vector[0];
    vectorY = vector[1];
    vectorZ = vector[2];
    result[0] = vectorW * matrix[12] + (vectorZ * matrix[8] + (vectorX * matrix[0] + vectorY * matrix[4]));
    result[1] = vectorW * matrix[13] + (vectorZ * matrix[9] + (vectorX * matrix[1] + vectorY * matrix[5]));
    result[2] = vectorW * matrix[14] + (vectorZ * matrix[10] + (vectorX * matrix[2] + vectorY * matrix[6]));
    result[3] = vectorW * matrix[15] + (vectorZ * matrix[11] + (vectorX * matrix[3] + vectorY * matrix[7]));
}
