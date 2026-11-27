#include "types.h"

typedef struct { void *p[0x18]; } G;
extern G gSceneRuntimeTaskAndSharedTextureControlStorage;
extern void Task_Kill(void *);

void MapCursor_StopUpdateAndDrawTasks(void)
{
    G *g = &gSceneRuntimeTaskAndSharedTextureControlStorage;
    if (g->p[0xf] != 0) {
        Task_Kill(g->p[0xf]);
        g->p[0xf] = 0;
    }
    if (g->p[0x10] != 0) {
        Task_Kill(g->p[0x10]);
        g->p[0x10] = 0;
    }
}
