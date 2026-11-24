#include "types.h"
extern void CTRDGi_SendtoPxi(u32);
extern void OS_Terminate(void);
void CTRDG_TerminateForPulledOut(void) {
    CTRDGi_SendtoPxi(2);
    OS_Terminate();
}
