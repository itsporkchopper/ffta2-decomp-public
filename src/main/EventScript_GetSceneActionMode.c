#include "save_data.h"
extern SaveEventState *SaveData_GetEventState(void);
u8 EventScript_GetSceneActionMode(void)
{
    return SaveData_GetEventState()->sceneActionMode;
}
