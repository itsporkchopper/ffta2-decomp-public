#include "types.h"
typedef struct { u8 pad[0x13c2]; u8 f; } S;
extern S *SaveData_GetSecondaryBlockThunk();
void MenuWidget_SetEntryResultBonusSelector(u8 v)
{
    SaveData_GetSecondaryBlockThunk()->f = v;
}
