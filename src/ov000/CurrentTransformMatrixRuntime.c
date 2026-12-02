#include "current_transform_matrix_storage.h"

typedef struct {
    s32 x, y, z, w;
} TransformPointVector;

#define fxm(a, b) ((s32)(((s64)(a) * (b) + 0x800) >> 12))

// gCurrentTransformYRow, gCurrentTransformZRow and gCurrentTransformTranslationRow
// are the second, third and fourth rows of gCurrentTransformMatrix.
extern s32 gCurrentTransformMatrix[];
extern s32 gCurrentTransformYRow[];
extern s32 gCurrentTransformZRow[];
extern s32 gCurrentTransformTranslationRow[];

extern void MI_CpuCopy8(void *source, void *destination, u32 byteCount);
extern void MTX_Concat44(void *a, void *b, void *c);

void Mtx_SetCurrent(void *source)
{
    MI_CpuCopy8(source, gCurrentTransformMatrix, 0x40);
}

void Graphics_SetCurrentTransformWithPostMatrix(void *source)
{
    MI_CpuCopy8(source, gCurrentTransformMatrix, 0x40);
    MTX_Concat44(gCurrentTransformMatrix, gCurrentTransformPostMatrix.post, gCurrentTransformMatrix);
}

void Graphics_CopyCurrentTransformMatrix(void *destination)
{
    MI_CpuCopy8(gCurrentTransformMatrix, destination, 0x40);
}

void Graphics_SetCurrentTransformMatrix(void *source)
{
    MI_CpuCopy8(source, gCurrentTransformMatrix, 0x40);
}

#pragma opt_propagation off
#pragma opt_loop_invariants off
void Mtx_TransformPoint(TransformPointVector *src, s32 *out)
{
    s32 i;
    TransformPointVector l;
    s32 tx, ty, tz;
    l = *src;
    i = 0;
    goto cond;
body:
    ty = fxm(gCurrentTransformYRow[i], l.y + (i - i));
    tx = fxm(gCurrentTransformMatrix[i], l.x + (i - i));
    tz = fxm(gCurrentTransformZRow[i], l.z + (i - i));
    out[i] = gCurrentTransformTranslationRow[i] + (tz + (tx + ty));
    i++;
cond:
    if (i < 3) goto body;
}
#pragma opt_loop_invariants reset
#pragma opt_propagation reset
