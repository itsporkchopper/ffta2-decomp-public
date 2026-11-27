#include "types.h"
typedef struct { u8 lo : 4; u8 f : 3; } R;
extern R *func_020f21b8(u32 id);
u32 MenuWidget_GetSavedEntryState(u32 id)
{
    return func_020f21b8(id)->lo;
}
