#include "types.h"
extern u8 *SaveData_GetEventState(void);
void EventScript_SetSceneActionMode(u8 sceneActionMode)
{
    SaveData_GetEventState()[4] = sceneActionMode;
}
