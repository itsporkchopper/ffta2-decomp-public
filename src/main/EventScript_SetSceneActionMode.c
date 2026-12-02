#include "save_data.h"
extern SaveEventState *SaveData_GetEventState(void);
void EventScript_SetSceneActionMode(u8 sceneActionMode)
{
    SaveData_GetEventState()->sceneActionMode = sceneActionMode;
}
