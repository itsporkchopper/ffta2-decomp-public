#include "types.h"

extern u16 gCurrentSceneId;
extern u16 gSceneSubmode;
extern u16 gPreviousSceneState;
extern u16 gRequestedSceneId;
extern void func_02101230(u32 a);

void Scene_RequestChange(u32 a)
{
    u16 x = gCurrentSceneId;
    u16 y = gSceneSubmode;
    gPreviousSceneState = x;
    *(&gPreviousSceneState + 1) = y;
    gRequestedSceneId = a | 0x8000;
    func_02101230(a);
}
