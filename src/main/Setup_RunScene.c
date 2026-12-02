#include "types.h"

typedef struct { u8 pad[8]; s32 state; } SetupTaskView;
extern char abs_00000002[];
extern void Overlay_LoadSlot(s32);
extern void Overlay_UnloadCurrent(void);
extern void Scene_RequestChange(s32);
extern void Setup_SequenceStep(SetupTaskView *);

void Setup_RunScene(SetupTaskView *task)
{
    switch (task->state) {
    case 0:
        task->state = 1;
        Overlay_LoadSlot((s32)abs_00000002);
        return;
    case 8:
        task->state = 7;
        Overlay_UnloadCurrent();
        Scene_RequestChange(9);
        return;
    default:
        Setup_SequenceStep(task);
        return;
    }
}
