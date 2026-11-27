#include "types.h"

typedef struct { void *p[0x18]; } G;
extern G gSceneRuntimeTaskAndSharedTextureControlStorage;
extern void *Task_Create(s32, void *, s32, s32);
extern void MapCursor_UpdateTask(void);
extern void MapCursor_DrawGlobal(void);

void MapCursor_EnsureUpdateAndDrawTasks(void)
{
    G *g = &gSceneRuntimeTaskAndSharedTextureControlStorage;
    if (g->p[0xf] == 0) {
        g->p[0xf] = Task_Create(6, MapCursor_UpdateTask, 0, 0xac);
    }
    if (g->p[0x10] == 0) {
        g->p[0x10] = Task_Create(6, MapCursor_DrawGlobal, 0, 0xb6);
    }
}
