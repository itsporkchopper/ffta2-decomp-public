#include "types.h"
extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32);
extern void SNDi_CallAlarmHandler(u32);
void SndCommand_HandleAlarmReply(u32 a, u32 b) {
    u32 s = OS_DisableInterrupts();
    SNDi_CallAlarmHandler(b);
    OS_RestoreInterrupts(s);
}
