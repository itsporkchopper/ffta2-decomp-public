#include "types.h"
typedef struct { s32 a, b, c; } V3;
typedef struct { u16 h; u16 pad; s32 a; s32 b; } D34;
extern D34 gScene3DProjectionRollAndOffsetsStorage;
extern const V3 gScene3DProjectionLookAtTarget;
extern const V3 gScene3DProjectionLookAtUp;
extern s32 Scene_GetCurrentId(void);
extern void Graphics_SetProjectionOffsetViewMatrix(s32 a, s32 b, u32 c, void *d);
extern s32 DualScreen3D_IsEnabled(void);
extern s32 DualScreen3D_GetSwapParity(void);
extern s32 Graphics_GetProjectionMatrixStorage(void);
extern void G3i_OrthoW_(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h, s32 i);
extern void G3i_LookAt_(void *a, void *b, void *c, s32 d, void *e);
extern void DualScreen3D_DrawRenderStateQuad(void);
extern void Graphics_StoreNormalizedViewColumns(void *p);
extern void Efx_DrawSceneInstances(void);
extern void ObjBounds_Reset(void);
void Scene3D_SetupProjection(void) {
    s32 big[12];
    V3 z;
    V3 v20;
    V3 v14;
    vu32 *g;
    *(vu32 *)0x4000444 = 0;
    switch (Scene_GetCurrentId()) {
    case 2:
    case 3:
        Graphics_SetProjectionOffsetViewMatrix(gScene3DProjectionRollAndOffsetsStorage.a, gScene3DProjectionRollAndOffsetsStorage.b, gScene3DProjectionRollAndOffsetsStorage.h, big);
        if (DualScreen3D_IsEnabled() != 0) {
            if (DualScreen3D_GetSwapParity() != 0) {
                G3i_OrthoW_(0xc00, -0xc00, 0x1000, -0x1000, 0, 0x80000, 0x1000, 1, Graphics_GetProjectionMatrixStorage());
            } else {
                G3i_OrthoW_(0x2400, 0xc00, 0x1000, -0x1000, 0, 0x80000, 0x1000, 1, Graphics_GetProjectionMatrixStorage());
            }
        } else {
            G3i_OrthoW_(0xc00, -0xc00, 0x1000, -0x1000, 0, 0x80000, 0x1000, 1, Graphics_GetProjectionMatrixStorage());
        }
        g = (vu32 *)0x4000440;
        g[0] = 2;
        g[0xb] = 0xc80;
        g[0xb] = 0xc80 - 0x1900;
        g[0xb] = 0x5000;
        DualScreen3D_DrawRenderStateQuad();
        break;
    case 4: case 5: case 6: case 7: case 8: case 9: case 10:
        v20 = gScene3DProjectionLookAtTarget;
        v14 = gScene3DProjectionLookAtUp;
        { s32 *p = (s32 *)&z; p[0] = 0; p[1] = 0; p[2] = 0; }
        G3i_OrthoW_(0, -0x1800, 0, -0x2000, 0, 0x80000, 0x1000, 1, Graphics_GetProjectionMatrixStorage());
        G3i_LookAt_(&z, &v14, &v20, 1, big);
        g = (vu32 *)0x4000440;
        g[0] = 2;
        g[0xb] = 0xc80;
        g[0xb] = 0xc80 - 0x1900;
        g[0xb] = 0x1000;
        break;
    default:
        break;
    }
    Graphics_StoreNormalizedViewColumns(big);
    Efx_DrawSceneInstances();
    *(vu32 *)0x4000448 = 1;
    ObjBounds_Reset();
}
