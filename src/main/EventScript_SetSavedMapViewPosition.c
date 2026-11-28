#include "types.h"
extern s16 *SaveData_GetMetadata(void);
void EventScript_SetSavedMapViewPosition(s16 viewX, s16 viewY)
{
    SaveData_GetMetadata()[0] = viewX;
    SaveData_GetMetadata()[1] = viewY;
}
