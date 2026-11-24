#include "types.h"
#pragma optimization_level 2
typedef struct { s32 v[3]; } R;
extern const s32 gQuaternionNextAxis[];
extern s32 FX_Sqrt(s32 x);
extern s32 FX_Div(s32 a, s32 b);
#define FM(a, b) ((s32)(((s64)(a) * (b) + 0x800) >> 12))
static inline s32 fxm(s32 a, s32 b) { return (s32)(((s64)a * b + 0x800) >> 12); }
void Quaternion_FromMatrix33Fx32(s32 *quaternionOut, R *matrix) {
    const s32 *coefficients = (const s32 *)matrix;
    s32 trace;
    s32 root, componentScale, i, j, k, xDifference, yDifference, zDifference;
    trace = (s32)((u32)coefficients[0] + (u32)coefficients[4] + (u32)coefficients[8]);
    if (trace >= 0) {
        root = FX_Sqrt((s32)((u32)trace + 0x1000));
        quaternionOut[3] = (s32)((((s64)root << 11) + 0x800) >> 12);
        componentScale = FX_Div(0x800, root);
        xDifference = (s32)((u32)matrix[2].v[1] - (u32)matrix[1].v[2]);
        quaternionOut[0] = FM(xDifference, componentScale);
        yDifference = (s32)((u32)matrix[0].v[2] - (u32)matrix[2].v[0]);
        quaternionOut[1] = FM(yDifference, componentScale);
        zDifference = (s32)((u32)matrix[1].v[0] - (u32)matrix[0].v[1]);
        quaternionOut[2] = FM(zDifference, componentScale);
    } else {
        i = 0;
        if (matrix[1].v[1] > matrix[0].v[0]) i = 1;
        if (matrix[2].v[2] > matrix[i].v[i]) i = 2;
        j = gQuaternionNextAxis[i];
        k = gQuaternionNextAxis[j];
        root = FX_Sqrt((s32)((u32)matrix[i].v[i] - ((u32)matrix[j].v[j] + (u32)matrix[k].v[k]) + 0x1000));
        quaternionOut[i] = root >> 1;
        componentScale = root;
        if (root != 0) componentScale = FX_Div(0x800, root);
        quaternionOut[j] = fxm((s32)((u32)matrix[j].v[i] + (u32)matrix[i].v[j]), componentScale);
        quaternionOut[k] = fxm((s32)((u32)matrix[k].v[i] + (u32)matrix[i].v[k]), componentScale);
        quaternionOut[3] = fxm((s32)((u32)matrix[k].v[j] - (u32)matrix[j].v[k]), componentScale);
    }
}
