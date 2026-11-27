#include "types.h"
extern u8 *SaveData_GetMetadata(void);
void SaveData_SetSelectedMessageIndex(u8 v)
{
    SaveData_GetMetadata()[0x44] = v;
}
