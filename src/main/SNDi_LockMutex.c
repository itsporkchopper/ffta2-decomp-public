#include "types.h"
extern u32 gSndMutex;
extern void OS_LockMutex(void *);
void SNDi_LockMutex(void) { OS_LockMutex(&gSndMutex); }
