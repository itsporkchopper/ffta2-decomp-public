#include "obj_window.h"
extern void Sound_PlayMenuEffect(int);
extern void HitRects_Unregister(s32);
void Obj_RequestClose(ObjWindow *window)
{
    if (window->lifecycleState == 3) return;
    window->lifecycleState = 3;
    if (window->kind != 2 && window->closeSoundSuppressed == 0) Sound_PlayMenuEffect(5);
    if (window->hitRectStorage == 0) return;
    HitRects_Unregister(window->hitRectStorage);
    window->hitRectStorage = 0;
}
