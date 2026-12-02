#include "types.h"
extern const u8 gObjDefaultListFrameTextureNameStorage[], gObjListFrameStyleOneTextureNameStorage[], gObjMirroredListFrameTextureNameStorage[];
extern void *UiTexture_FindByName(const u8 *);
extern void *UiTexture_GetRect(void *, s32);

void *Obj_GetListFrameTextureRects(void **textureRectOutputs, s32 frameStyle)
{
    void *frameTexture = 0;
    switch (frameStyle) {
    case 0:
        frameTexture = UiTexture_FindByName(gObjDefaultListFrameTextureNameStorage);
        textureRectOutputs[0] = UiTexture_GetRect(frameTexture, 0);
        textureRectOutputs[1] = UiTexture_GetRect(frameTexture, 1);
        textureRectOutputs[2] = UiTexture_GetRect(frameTexture, 2);
        textureRectOutputs[3] = UiTexture_GetRect(frameTexture, 3);
        textureRectOutputs[4] = UiTexture_GetRect(frameTexture, 4);
        textureRectOutputs[5] = UiTexture_GetRect(frameTexture, 5);
        textureRectOutputs[6] = UiTexture_GetRect(frameTexture, 6);
        textureRectOutputs[7] = UiTexture_GetRect(frameTexture, 7);
        textureRectOutputs[8] = UiTexture_GetRect(frameTexture, 8);
        break;
    case 1:
        frameTexture = UiTexture_FindByName(gObjListFrameStyleOneTextureNameStorage);
        textureRectOutputs[0] = UiTexture_GetRect(frameTexture, 0);
        textureRectOutputs[1] = UiTexture_GetRect(frameTexture, 1);
        textureRectOutputs[2] = UiTexture_GetRect(frameTexture, 2);
        textureRectOutputs[3] = UiTexture_GetRect(frameTexture, 3);
        textureRectOutputs[4] = UiTexture_GetRect(frameTexture, 4);
        textureRectOutputs[5] = UiTexture_GetRect(frameTexture, 5);
        textureRectOutputs[6] = UiTexture_GetRect(frameTexture, 6);
        textureRectOutputs[7] = UiTexture_GetRect(frameTexture, 7);
        textureRectOutputs[8] = UiTexture_GetRect(frameTexture, 8);
        break;
    case 2:
        frameTexture = UiTexture_FindByName(gObjMirroredListFrameTextureNameStorage);
        textureRectOutputs[0] = UiTexture_GetRect(frameTexture, 0);
        textureRectOutputs[1] = UiTexture_GetRect(frameTexture, 1);
        textureRectOutputs[2] = UiTexture_GetRect(frameTexture, 0);
        textureRectOutputs[3] = UiTexture_GetRect(frameTexture, 3);
        textureRectOutputs[4] = UiTexture_GetRect(frameTexture, 4);
        textureRectOutputs[5] = UiTexture_GetRect(frameTexture, 3);
        textureRectOutputs[6] = UiTexture_GetRect(frameTexture, 0);
        textureRectOutputs[7] = UiTexture_GetRect(frameTexture, 1);
        textureRectOutputs[8] = UiTexture_GetRect(frameTexture, 0);
        break;
    }
    return frameTexture;
}
