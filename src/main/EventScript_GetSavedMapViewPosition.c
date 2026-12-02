#include "save_data.h"
extern SaveMetadata *SaveData_GetMetadata(void);
void EventScript_GetSavedMapViewPosition(s16 *viewXOut, s16 *viewYOut)
{
    if (viewXOut != 0) *viewXOut = SaveData_GetMetadata()->mapViewX;
    if (viewYOut != 0) *viewYOut = SaveData_GetMetadata()->mapViewY;
}
