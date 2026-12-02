#include "scene_runtime_tasks.h"

typedef char SceneRuntimeTaskControlSize[(sizeof(SceneRuntimeTaskControl) == 0x64) ? 1 : -1];
SceneRuntimeTaskControl gSceneRuntimeTaskAndSharedTextureControlStorage;


extern const char gSceneSystemWindowOneTextureNameStorage[];
extern const char gSceneSystemWindowTwoTextureNameStorage[];
extern const char gSceneSystemWindowThreeTextureNameStorage[];
extern const char gSceneMiscWindowTextureNameStorage[];
extern const char gSceneAlternateSystemWindowTextureNameStorage[];
extern const char gSceneWindowTitleTextureLoadNameStorage[];
extern const char gSceneSwordCursorTextureNameStorage[];
extern const char gSceneEventWindowTextureNameStorage[];
extern const char gSceneSharedFigureTextureNameStorage[];
extern const char gSceneSharedSignalTextureNameStorage[];
extern const char gSceneStatusIconTextureNameStorage[];
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern void SystemData_LoadTable(s32 idx, s32 b);
extern s32 Scene_GetSubmode(void);
extern void UiTexture_GetOrLoad(s32 a, const char *name, s32 b, s32 c);

void Scene_BeginSharedResourceLoads(s32 m)
{
    MI_CpuFill8(&gSceneRuntimeTaskAndSharedTextureControlStorage, 0, sizeof(gSceneRuntimeTaskAndSharedTextureControlStorage));
    if (m == 10) {
        return;
    }
    if (m != 7) {
        SystemData_LoadTable(3, -1);
        SystemData_LoadTable(2, -1);
    }
    if (m == 2) {
        if (Scene_GetSubmode() != 3) {
            SystemData_LoadTable(0x15, -1);
        }
    }
    UiTexture_GetOrLoad(0, gSceneSystemWindowOneTextureNameStorage, 2, 0);
    if (m != 7) {
        UiTexture_GetOrLoad(0, gSceneSystemWindowTwoTextureNameStorage, 2, 0);
    }
    if (m == 2) {
        UiTexture_GetOrLoad(0, gSceneSystemWindowThreeTextureNameStorage, 2, 0);
    }
    UiTexture_GetOrLoad(0, gSceneMiscWindowTextureNameStorage, 2, 0);
    if (m == 2) {
        UiTexture_GetOrLoad(0, gSceneAlternateSystemWindowTextureNameStorage, 2, 0);
    }
    if (m != 7) {
        UiTexture_GetOrLoad(0, gSceneWindowTitleTextureLoadNameStorage, 2, 0);
        UiTexture_GetOrLoad(0, gSceneSwordCursorTextureNameStorage, 2, 0);
    }
    UiTexture_GetOrLoad(0, gSceneEventWindowTextureNameStorage, 2, 0);
    if (m != 7) {
        UiTexture_GetOrLoad(0, gSceneSharedFigureTextureNameStorage, 2, 0);
        UiTexture_GetOrLoad(0, gSceneSharedSignalTextureNameStorage, 2, 0);
    }
    if (m == 2) {
        if (Scene_GetSubmode() != 3) {
            UiTexture_GetOrLoad(0, gSceneStatusIconTextureNameStorage, 2, 0);
        }
    }
}
