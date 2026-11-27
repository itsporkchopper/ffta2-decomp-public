#include "types.h"
extern void Scene_SetSubmode();
extern void EventScript_ResetAndSelectSceneResources();
extern void EventScript_SetSavedEventFileIndexThunk();
extern void EventScript_Enqueue();
s32 EventScript_QueueSceneEntry(s32 a)
{
    s32 n;
    if (a == 10) {
        Scene_SetSubmode(0);
        return 3;
    }
    if (a == 13) a = 10;
    if (a <= 0) a = 1;
    n = a - 1;
    EventScript_ResetAndSelectSceneResources(0xffff, 0, 0);
    if (a == 12) {
        EventScript_SetSavedEventFileIndexThunk(0x2b);
    } else {
        EventScript_SetSavedEventFileIndexThunk((u16)(n + 0x20));
    }
    EventScript_Enqueue(0);
    if (a == 12) {
        Scene_SetSubmode(8);
    } else {
        Scene_SetSubmode((u16)(n + 1));
    }
    return 2;
}
