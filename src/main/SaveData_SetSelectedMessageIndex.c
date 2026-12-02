#include "save_data.h"
extern SaveMetadata *SaveData_GetMetadata(void);
void SaveData_SetSelectedMessageIndex(u8 messageIndex)
{
    SaveData_GetMetadata()->selectedMessageIndex = messageIndex;
}
