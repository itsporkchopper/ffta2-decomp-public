#include "types.h"
extern u32 data_02129a88;
BOOL Battle_IsActorResourceRefreshTaskAbsent(void)
{
    return data_02129a88 == 0;
}
