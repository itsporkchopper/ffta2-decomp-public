#include "types.h"
extern s16 *SaveData_GetMetadata(void);
void EventScript_GetSavedMapViewPosition(s16 *viewXOut, s16 *viewYOut)
{
    if (viewXOut != 0) *viewXOut = SaveData_GetMetadata()[0];
    if (viewYOut != 0) *viewYOut = SaveData_GetMetadata()[1];
}
