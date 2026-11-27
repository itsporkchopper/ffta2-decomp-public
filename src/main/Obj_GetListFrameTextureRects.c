#include "types.h"
extern const u8 gObjDefaultListFrameTextureNameStorage[], gObjListFrameStyleOneTextureNameStorage[], gObjMirroredListFrameTextureNameStorage[];
extern void *UiTexture_FindByName(const u8 *);
extern void *UiTexture_GetRect(void *, s32);

void *Obj_GetListFrameTextureRects(void **o, s32 k)
{
    void *t = 0;
    switch (k) {
    case 0:
        t = UiTexture_FindByName(gObjDefaultListFrameTextureNameStorage);
        o[0] = UiTexture_GetRect(t, 0);
        o[1] = UiTexture_GetRect(t, 1);
        o[2] = UiTexture_GetRect(t, 2);
        o[3] = UiTexture_GetRect(t, 3);
        o[4] = UiTexture_GetRect(t, 4);
        o[5] = UiTexture_GetRect(t, 5);
        o[6] = UiTexture_GetRect(t, 6);
        o[7] = UiTexture_GetRect(t, 7);
        o[8] = UiTexture_GetRect(t, 8);
        break;
    case 1:
        t = UiTexture_FindByName(gObjListFrameStyleOneTextureNameStorage);
        o[0] = UiTexture_GetRect(t, 0);
        o[1] = UiTexture_GetRect(t, 1);
        o[2] = UiTexture_GetRect(t, 2);
        o[3] = UiTexture_GetRect(t, 3);
        o[4] = UiTexture_GetRect(t, 4);
        o[5] = UiTexture_GetRect(t, 5);
        o[6] = UiTexture_GetRect(t, 6);
        o[7] = UiTexture_GetRect(t, 7);
        o[8] = UiTexture_GetRect(t, 8);
        break;
    case 2:
        t = UiTexture_FindByName(gObjMirroredListFrameTextureNameStorage);
        o[0] = UiTexture_GetRect(t, 0);
        o[1] = UiTexture_GetRect(t, 1);
        o[2] = UiTexture_GetRect(t, 0);
        o[3] = UiTexture_GetRect(t, 3);
        o[4] = UiTexture_GetRect(t, 4);
        o[5] = UiTexture_GetRect(t, 3);
        o[6] = UiTexture_GetRect(t, 0);
        o[7] = UiTexture_GetRect(t, 1);
        o[8] = UiTexture_GetRect(t, 0);
        break;
    }
    return t;
}
