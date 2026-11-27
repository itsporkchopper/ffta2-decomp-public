#include "types.h"
extern s32 func_0208890c(void);
extern void Scene_ReleaseCommonResources(void);
extern s32 Scene_GetSubmode(void);
extern void MenuGraphics_PollSubTilemapSceneRestart(void);
s32 EventScript_OpReleaseCommonSceneResources(u32 *o, void *p)
{
    if (func_0208890c() == 0) return 0x10;
    Scene_ReleaseCommonResources();
    if (Scene_GetSubmode() == 8) return 0x10;
    o[7] = (u32)MenuGraphics_PollSubTilemapSceneRestart;
    return 0x15;
}
