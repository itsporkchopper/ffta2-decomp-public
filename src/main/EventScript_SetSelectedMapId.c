#include "save_data.h"

extern SaveSceneLoadParameters *SaveData_GetSceneLoadParameters(void);

void EventScript_SetSelectedMapId(u16 mapId)
{
    SaveData_GetSceneLoadParameters()->selectedMapId = mapId;
}
