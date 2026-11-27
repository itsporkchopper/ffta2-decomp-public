#include "types.h"
typedef struct { u8 pad[0xc]; void (*cb)(s32); } O;
extern char abs_00000006[];
extern void Overlay_LoadSlot(s32);
extern s32 WorldMapMini_Run(O *);
extern void Overlay_UnloadCurrent(void);
extern void EventScript_QueueSceneEntry(s32);
extern void Scene_RequestChange(void);
void WorldMapMini_RunScene(O *o)
{
    s32 r;
    Overlay_LoadSlot((s32)abs_00000006);
    r = WorldMapMini_Run(o);
    Overlay_UnloadCurrent();
    EventScript_QueueSceneEntry(r == 2 ? 2 : 6);
    Scene_RequestChange();
    for (;;) {
        o->cb(1);
    }
}
