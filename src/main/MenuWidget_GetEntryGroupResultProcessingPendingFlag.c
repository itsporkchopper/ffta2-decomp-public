#include "types.h"
typedef struct { u8 pad[0x3390]; u16 lo : 13; u16 a : 1; u16 b : 1; u16 c : 1; } S;
extern S *SaveData_GetMainBlock();
u32 MenuWidget_GetEntryGroupResultProcessingPendingFlag(void)
{
    return SaveData_GetMainBlock()->b;
}
