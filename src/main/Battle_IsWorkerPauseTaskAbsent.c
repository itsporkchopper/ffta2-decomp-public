#include "types.h"
extern u32 data_02129a8c;
BOOL Battle_IsWorkerPauseTaskAbsent(void)
{
    return data_02129a8c == 0;
}
