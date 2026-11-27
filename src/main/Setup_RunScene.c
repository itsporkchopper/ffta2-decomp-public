#include "types.h"

typedef struct { u8 pad[8]; s32 f8; } T;
extern char abs_00000002[];
extern void Overlay_LoadSlot(s32);
extern void Overlay_UnloadCurrent(void);
extern void Scene_RequestChange(s32);
extern void Setup_SequenceStep(T *);

void Setup_RunScene(T *t)
{
    switch (t->f8) {
    case 0:
        t->f8 = 1;
        Overlay_LoadSlot((s32)abs_00000002);
        return;
    case 8:
        t->f8 = 7;
        Overlay_UnloadCurrent();
        Scene_RequestChange(9);
        return;
    default:
        Setup_SequenceStep(t);
        return;
    }
}
