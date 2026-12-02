#include "save_data.h"
extern SaveMetadata *SaveData_GetMetadata(void);
void EventScript_SetSavedMapViewPosition(s16 viewX, s16 viewY)
{
    SaveData_GetMetadata()->mapViewX = viewX;
    SaveData_GetMetadata()->mapViewY = viewY;
}
