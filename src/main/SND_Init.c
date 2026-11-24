#include "types.h"
extern u32 gSndInitialized;
extern u32 gSndMutex;
extern void OS_InitMutex(void *);
extern void SND_CommandInit(void);
extern void SND_AlarmInit(void);
void SND_Init(void) {
    if (gSndInitialized != 0) return;
    gSndInitialized = 1;
    OS_InitMutex(&gSndMutex);
    SND_CommandInit();
    SND_AlarmInit();
}
