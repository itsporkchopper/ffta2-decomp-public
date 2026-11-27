#include "types.h"
extern s16 *SaveData_GetMetadata(void);
void EventScript_SetSavedMapViewPosition(s16 a, s16 b)
{
    SaveData_GetMetadata()[0] = a;
    SaveData_GetMetadata()[1] = b;
}
