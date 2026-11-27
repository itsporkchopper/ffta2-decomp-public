#include "types.h"

typedef struct { void *p[0x18]; } G;
extern G data_0212ee2c;
extern void Task_Kill(void *);

void Scene_StopRuntimeTasks(void)
{
    G *g = &data_0212ee2c;
    s32 i = 0;
    void *z = 0;
    goto cond;
body:
    if (g->p[i] != 0) {
        Task_Kill(g->p[i]);
        g->p[i] = z;
    }
    i++;
cond:
    if (i < 0x18) goto body;
}
