#include "types.h"
typedef struct { u32 f0; u32 f4; } G;
extern G data_0212ef14;
extern void func_020931d0(void);
extern void Thread_CallWithTemporaryStack(void *, u32, s32, s32, s32, s32, s32);
void Battle_RunTileSearchWorker(s32 a)
{
    Thread_CallWithTemporaryStack(func_020931d0, data_0212ef14.f4, 0x1000, a, 0, 0, 0);
}
