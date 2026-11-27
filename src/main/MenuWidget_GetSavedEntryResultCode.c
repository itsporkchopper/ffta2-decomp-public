#include "types.h"
typedef struct { u8 a : 4; u8 b : 3; u8 c : 1; } S;
extern S *MenuWidget_GetSavedEntryRecord();
u32 MenuWidget_GetSavedEntryResultCode(void)
{
    return MenuWidget_GetSavedEntryRecord()->b;
}
