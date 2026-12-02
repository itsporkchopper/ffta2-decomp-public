#include "save_data.h"

extern SaveSceneLoadParameters *SaveData_GetSceneLoadParameters(void);

u8 *EventScript_GetSceneLoadParameters(void)
{
    return &SaveData_GetSceneLoadParameters()->paletteVariantSelector;
}
