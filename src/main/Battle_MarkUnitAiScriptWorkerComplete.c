#include "types.h"
extern struct { u8 p[0xa]; u16 f; } *data_02131168;
void Battle_MarkUnitAiScriptWorkerComplete(void)
{
    data_02131168->f |= 2;
}
