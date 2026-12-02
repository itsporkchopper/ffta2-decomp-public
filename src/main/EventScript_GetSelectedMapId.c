#include "save_data.h"

extern SaveSceneLoadParameters *SaveData_GetSceneLoadParameters(void);

u16 EventScript_GetSelectedMapId(void)
{
    return SaveData_GetSceneLoadParameters()->selectedMapId;
}
