#include "types.h"
typedef struct { u8 lo : 4; u8 f : 3; } R;
extern R *MenuWidget_GetSavedEntryRecord(u32 id);
u32 MenuWidget_GetSavedEntryState(u32 id)
{
    return MenuWidget_GetSavedEntryRecord(id)->lo;
}
