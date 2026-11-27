#include "types.h"
extern s32 MenuWidget_GetSavedEntryState();
s32 EventScript_QuerySavedEntryState()
{
    return MenuWidget_GetSavedEntryState();
}
