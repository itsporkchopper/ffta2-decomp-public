#include "types.h"
extern u16 gScene3DProjectionRollAndOffsetsStorage;
void Scene3D_SetProjectionRoll(u16 v) {
    gScene3DProjectionRollAndOffsetsStorage = v;
}
