#include "types.h"

typedef struct { u32 lo : 16; u32 savedSceneResourceEntryId : 16; } H;
extern H *SaveData_GetSecondaryBlockThunk(void);

void EventScript_SetSavedSceneResourceEntryId(u16 entryId)
{
    SaveData_GetSecondaryBlockThunk()->savedSceneResourceEntryId = entryId;
}
