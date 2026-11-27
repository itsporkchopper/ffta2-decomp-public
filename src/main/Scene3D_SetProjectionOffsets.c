#include "types.h"
extern u8 gScene3DProjectionRollAndOffsetsStorage[];
void Scene3D_SetProjectionOffsets(s32 a, s32 b) {
    *(s32 *)(gScene3DProjectionRollAndOffsetsStorage + 4) = a;
    *(s32 *)(gScene3DProjectionRollAndOffsetsStorage + 8) = b;
}
