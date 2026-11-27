#include "types.h"

extern void Scene_RunMenuTask(void);

void Scene_RunMenuTaskThunk(void)
{
    Scene_RunMenuTask();
}
