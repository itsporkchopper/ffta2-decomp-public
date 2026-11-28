#include "types.h"
extern u16 gScene3DProjectionRollAndOffsetsStorage;
void Scene3D_SetProjectionRoll(u16 projectionRoll) {
    gScene3DProjectionRollAndOffsetsStorage = projectionRoll;
}
