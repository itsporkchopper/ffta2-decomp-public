#include "types.h"

typedef struct { u8 pad[0x48]; s32 f48; } G;
extern G gSceneRuntimeTaskAndSharedTextureControlStorage;
extern s32 Task_Create(s32, void *, s32, s32);
extern void Scene_RunMenuTaskThunk(void);

void Scene_StartMenuTaskIfAbsent(void)
{
    G *g = &gSceneRuntimeTaskAndSharedTextureControlStorage;
    if (g->f48 != 0) return;
    g->f48 = Task_Create(5, Scene_RunMenuTaskThunk, 0x2000, 0xb0);
}
