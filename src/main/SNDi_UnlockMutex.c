#include "types.h"
extern u32 gSndMutex;
extern void OS_UnlockMutex(void *);
void SNDi_UnlockMutex(void) { OS_UnlockMutex(&gSndMutex); }
