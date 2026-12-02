#include "types.h"
typedef struct { s32 x, y, z; } VecFx32;
void VEC_CrossProduct(VecFx32 *firstVector, VecFx32 *secondVector, VecFx32 *dst)
{
    s32 x = (s32)(((s64)firstVector->y * secondVector->z - (s64)firstVector->z * secondVector->y + 0x800) >> 12);
    s32 y = (s32)(((s64)firstVector->z * secondVector->x - (s64)firstVector->x * secondVector->z + 0x800) >> 12);
    s32 z = (s32)(((s64)firstVector->x * secondVector->y - (s64)firstVector->y * secondVector->x + 0x800) >> 12);
    dst->x = x; dst->y = y; dst->z = z;
}
