#include "types.h"

typedef struct {
    u8 pad[0xc];
    void (*yield)(s32);
} O;

extern char abs_00000009[];
extern void Overlay_LoadSlot(s32 overlayId);
extern u16 SaveMenu_Main(void *taskContext);
extern void Overlay_UnloadCurrent(void);
extern void Rand_Init(void);
extern void Scene_RequestChange(u32 a);

void SaveMenu_RunScene(O *taskContext)
{
    u32 nextScene;
    s32 one;
    Overlay_LoadSlot((s32)abs_00000009);
    nextScene = SaveMenu_Main(taskContext);
    Overlay_UnloadCurrent();
    Rand_Init();
    Scene_RequestChange((u16)nextScene);
    one = 1;
    for (;;) {
        taskContext->yield(one);
    }
}
