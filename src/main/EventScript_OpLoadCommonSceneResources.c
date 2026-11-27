#include "types.h"
extern s32 func_0208891c(void);
extern s32 Scene_GetSubmode(void);
s32 EventScript_OpLoadCommonSceneResources(void *o, void *p)
{
    if (func_0208891c() == 0) return 0x10;
    if (Scene_GetSubmode() == 8) return 0x20;
    return 0x1f;
}
