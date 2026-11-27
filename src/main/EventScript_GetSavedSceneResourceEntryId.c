#include "types.h"

typedef struct { u32 lo : 16; u32 hi : 16; } H;
extern H *SaveData_GetSecondaryBlockThunk(void);

u16 EventScript_GetSavedSceneResourceEntryId(void)
{
    return SaveData_GetSecondaryBlockThunk()->hi;
}
