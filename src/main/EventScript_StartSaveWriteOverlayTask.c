#include "types.h"

typedef struct { u8 pad[0x48]; s32 f48; } G;
extern G gSceneRuntimeTaskAndSharedTextureControlStorage;
extern s32 Task_Create(s32, void *, s32, s32);
extern void SaveWrite_RunOverlayTask(void);

void EventScript_StartSaveWriteOverlayTask(void)
{
    G *g = &gSceneRuntimeTaskAndSharedTextureControlStorage;
    if (g->f48 != 0) return;
    g->f48 = Task_Create(5, SaveWrite_RunOverlayTask, 0x4000, 0xb0);
}
