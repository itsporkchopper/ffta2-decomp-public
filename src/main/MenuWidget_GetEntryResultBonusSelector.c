#include "types.h"
typedef struct { u8 pad[0x13c2]; u8 f; } S;
extern S *SaveData_GetSecondaryBlockThunk();
u8 MenuWidget_GetEntryResultBonusSelector(void)
{
    return SaveData_GetSecondaryBlockThunk()->f;
}
