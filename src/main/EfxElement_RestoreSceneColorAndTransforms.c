#include "types.h"
typedef struct {
    u8 p0[0xfc];
    u8 affectedColorLayerMask;
    u8 sceneColorMode;
    u8 layerColorRestoreEnabled;
    u8 sceneColorUpdatesDisabled : 1;
    u8 sceneTransformUpdatesDisabled : 1;
} EfxSceneRestoreResourceControlView;
typedef struct {
    u8 p0[0x10];
    EfxSceneRestoreResourceControlView *elementResource;
    u8 p14[0x200 - 0x14];
    u8 p200[0x24];
    u16 savedLayer1Color;
    u8 p226[0];
} EfxSceneRestoreElementPrefixView;
extern void Map_SetLayerColor(s32 layerIndex, s32 colorRgb15);
extern void Map_SetLayerColorIntensity(s32 layerIndex, s32 colorIntensity);
extern void Map_SetLayerColorMode(s32 layerIndex, s32 colorMode);
extern s32 Efx_GetSceneRuntimeState(void);
extern void Map_SetEnvironmentLayerAlpha(s32 layerIndex, s32 alpha);
extern void Map_SetLayerOffsets(s32 layerIndex, s32 offsetX, s32 offsetY);
extern void Map_SetLayerRotation(s32 layerIndex, s32 rollAngle);
extern void Battle_SetDrawViewOffset(s32 offsetX, s32 offsetY);
extern void Battle_SetDrawViewRoll(s32 rollAngle);
extern void Scene3D_SetProjectionOffsets(s32 offsetX, s32 offsetY);
extern void Scene3D_SetProjectionRoll(s32 rollAngle);
void EfxElement_RestoreSceneColorAndTransforms(u8 *element)
{
    EfxSceneRestoreResourceControlView *elementResource = *(EfxSceneRestoreResourceControlView **)(element + 0x10);
    if (elementResource->sceneColorUpdatesDisabled == 0 && elementResource->layerColorRestoreEnabled != 0) {
        if (elementResource->affectedColorLayerMask & 1) {
            Map_SetLayerColor(0, 0x7fff);
            Map_SetLayerColorIntensity(0, 0x1f);
            Map_SetLayerColorMode(0, 0);
        }
        if (elementResource->affectedColorLayerMask & 2) {
            Map_SetLayerColor(2, 0x7fff);
            Map_SetLayerColorIntensity(2, 0x1f);
            Map_SetLayerColorMode(2, 0);
        }
        if (elementResource->affectedColorLayerMask & 4) {
            Map_SetLayerColor(1, *(u16 *)(element + 0x224));
            if (Efx_GetSceneRuntimeState() == 0) {
                Map_SetEnvironmentLayerAlpha(1, element[0x226]);
            }
            Map_SetLayerColorIntensity(1, element[0x227]);
            Map_SetLayerColorMode(1, 0);
        }
    }
    if (elementResource->sceneTransformUpdatesDisabled == 0) {
        Map_SetLayerOffsets(0, 0, 0);
        Map_SetLayerRotation(0, 0);
        Map_SetLayerOffsets(1, 0, 0);
        Map_SetLayerRotation(1, 0);
        Battle_SetDrawViewOffset(0, 0);
        Battle_SetDrawViewRoll(0);
        Scene3D_SetProjectionOffsets(0, 0);
        Scene3D_SetProjectionRoll(0);
    }
}
