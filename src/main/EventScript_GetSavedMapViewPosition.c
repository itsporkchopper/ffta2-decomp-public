#include "types.h"
extern s16 *SaveData_GetMetadata(void);
void EventScript_GetSavedMapViewPosition(s16 *a, s16 *b)
{
    if (a != 0) *a = SaveData_GetMetadata()[0];
    if (b != 0) *b = SaveData_GetMetadata()[1];
}
