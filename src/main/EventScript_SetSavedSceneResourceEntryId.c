#include "types.h"

typedef struct { u32 lo : 16; u32 hi : 16; } H;
extern H *SaveData_GetSecondaryBlockThunk(void);

void EventScript_SetSavedSceneResourceEntryId(u16 v)
{
    SaveData_GetSecondaryBlockThunk()->hi = v;
}
