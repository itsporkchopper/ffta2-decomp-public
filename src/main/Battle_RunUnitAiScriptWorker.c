#include "types.h"
extern struct { u8 p[0x1c]; u32 f; } *data_02131168;
extern void func_020c35c4();
extern void Thread_CallWithTemporaryStack(void *fn, u32 a, u32 b, u32 c, u32 d, u32 e, u32 f);
void Battle_RunUnitAiScriptWorker(u32 a)
{
    Thread_CallWithTemporaryStack(func_020c35c4, data_02131168->f, 0x1700, a, 0, 0, 0);
}
