#include "types.h"

extern void OS_InitArena(void);
extern void PXI_Init(void);
extern void OS_InitLock(void);
extern void OS_InitArenaEx(void);
extern void OS_InitIrqTable(void);
extern void OS_SetIrqStackChecker(void);
extern void OS_InitException(void);
extern void MI_Init(void);
extern void OS_InitVAlarm(void);
extern void OSi_InitVramExclusive(void);
extern void OS_InitThread(void);
extern void OS_InitReset(void);
extern void CTRDG_Init(void);
extern void CARD_Init(void);
extern void func_0200e0cc(void);
extern void OSi_WaitVCount0(void);

void OS_Init(void)
{
    OS_InitArena();
    PXI_Init();
    OS_InitLock();
    OS_InitArenaEx();
    OS_InitIrqTable();
    OS_SetIrqStackChecker();
    OS_InitException();
    MI_Init();
    OS_InitVAlarm();
    OSi_InitVramExclusive();
    OS_InitThread();
    OS_InitReset();
    CTRDG_Init();
    CARD_Init();
    func_0200e0cc();
    OSi_WaitVCount0();
}
