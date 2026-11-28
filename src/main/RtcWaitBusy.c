#include "types.h"
extern u32 gRtcRequestLockWaitBase;
void RtcWaitBusy(void) { volatile u32 *p = (volatile u32 *)&gRtcRequestLockWaitBase; while (*p == 1) {} }
