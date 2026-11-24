#include "types.h"

extern void OS_InitArena(void);
extern void PXI_Init(void);
extern void OS_InitLock(void);
extern void OS_InitArenaEx(void);
extern void OS_InitIrqTable(void);
extern void OS_SetIrqStackChecker(void);
extern void func_02008314(void);
extern void func_02009a4c(void);
extern void func_02008ad0(void);
extern void func_02008ddc(void);
extern void OS_InitThread(void);
extern void func_02008bc4(void);
extern void func_02010ba4(void);
extern void func_020103dc(void);
extern void func_0200e0cc(void);
extern void func_02007bd4(void);

void OS_Init(void)
{
    OS_InitArena();
    PXI_Init();
    OS_InitLock();
    OS_InitArenaEx();
    OS_InitIrqTable();
    OS_SetIrqStackChecker();
    func_02008314();
    func_02009a4c();
    func_02008ad0();
    func_02008ddc();
    OS_InitThread();
    func_02008bc4();
    func_02010ba4();
    func_020103dc();
    func_0200e0cc();
    func_02007bd4();
}
