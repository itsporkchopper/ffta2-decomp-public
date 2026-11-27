#include "types.h"

extern void Scene_StartMenuTaskIfAbsent(void);

void Scene_StartMenuTaskThunk(void)
{
    Scene_StartMenuTaskIfAbsent();
}
