#include "types.h"
extern s32 Scene_RequestCommonResources(void);
extern s32 Scene_GetSubmode(void);
s32 EventScript_OpLoadCommonSceneResources(void *o, void *p)
{
    if (Scene_RequestCommonResources() == 0) return 0x10;
    if (Scene_GetSubmode() == 8) return 0x20;
    return 0x1f;
}
