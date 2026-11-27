#include "types.h"
extern struct { u8 p[0xa]; u16 f; } *data_02131168;
s32 Battle_IsUnitAiScriptWorkerPending(void)
{
    if (data_02131168 == 0) return 0;
    return (data_02131168->f & 2) == 0;
}
