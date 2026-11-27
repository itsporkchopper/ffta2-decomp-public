#include "types.h"

typedef struct { void *p[0x18]; } G;
extern G data_0212ee2c;
extern void Task_Pause(void *);

void Scene_PauseBattleRuntimeTasks(void)
{
    G *g = &data_0212ee2c;
    if (g->p[0] != 0) Task_Pause(g->p[0]);
    if (g->p[1] != 0) Task_Pause(g->p[1]);
    if (g->p[2] != 0) Task_Pause(g->p[2]);
    if (g->p[3] != 0) Task_Pause(g->p[3]);
}
