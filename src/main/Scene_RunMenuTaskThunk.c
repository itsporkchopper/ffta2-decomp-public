#include "types.h"

extern void Scene_RunMenuTask(void *task);

void Scene_RunMenuTaskThunk(void *task)
{
    Scene_RunMenuTask(task);
}
