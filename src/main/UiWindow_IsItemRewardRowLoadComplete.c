#include "types.h"
typedef struct { u8 pad[0x7c]; u8 b7c; } O;
s32 UiWindow_IsItemRewardRowLoadComplete(O *rowWindow)
{
    return rowWindow->b7c >= 3;
}
