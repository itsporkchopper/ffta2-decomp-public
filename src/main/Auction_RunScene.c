#include "types.h"

typedef struct O { u8 pad[0xc]; void (*f0c)(s32); } O;
extern char abs_00000004[];
extern void Overlay_LoadSlot(s32 a);
extern void Auction_Main(void *o);
extern void Overlay_UnloadCurrent(void);
extern void EventScript_QueueSceneEntry(s32 a);
extern void Scene_RequestChange(void);

void Auction_RunScene(O *o)
{
    Overlay_LoadSlot((s32)abs_00000004);
    Auction_Main(o);
    Overlay_UnloadCurrent();
    EventScript_QueueSceneEntry(2);
    Scene_RequestChange();
    for (;;) {
        o->f0c(1);
    }
}
