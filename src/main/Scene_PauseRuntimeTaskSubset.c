#include "types.h"

typedef struct { void *p[0x18]; } G;
extern G gSceneRuntimeTaskAndSharedTextureControlStorage;
extern void Task_Pause(void *);

void Scene_PauseRuntimeTaskSubset(s32 m)
{
    G *g = &gSceneRuntimeTaskAndSharedTextureControlStorage;
    if (m == 0) {
    if (g->p[8] != 0) Task_Pause(g->p[8]);
    if (g->p[10] != 0) Task_Pause(g->p[10]);
    } else if (m == 1) {
    if (g->p[0] != 0) Task_Pause(g->p[0]);
    if (g->p[1] != 0) Task_Pause(g->p[1]);
    if (g->p[2] != 0) Task_Pause(g->p[2]);
    if (g->p[3] != 0) Task_Pause(g->p[3]);
    if (g->p[4] != 0) Task_Pause(g->p[4]);
    if (g->p[5] != 0) Task_Pause(g->p[5]);
    if (g->p[7] != 0) Task_Pause(g->p[7]);
    if (g->p[8] != 0) Task_Pause(g->p[8]);
    if (g->p[10] != 0) Task_Pause(g->p[10]);
    if (g->p[15] != 0) Task_Pause(g->p[15]);
    if (g->p[16] != 0) Task_Pause(g->p[16]);
    }
}
