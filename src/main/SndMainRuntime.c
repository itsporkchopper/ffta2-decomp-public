#include "types.h"

typedef struct SoundMutex SoundMutex;

struct SoundMutex {
    void *waitQueueHead;
    void *waitQueueTail;
    void *ownerThread;
    s32 lockCount;
    SoundMutex *next;
    SoundMutex *previous;
};

typedef char SoundMutexSize[(sizeof(SoundMutex) == 0x18) ? 1 : -1];

SoundMutex gSndMutex;
BOOL gSndInitialized;

extern void OS_InitMutex(SoundMutex *);
extern void OS_LockMutex(SoundMutex *);
extern void OS_UnlockMutex(SoundMutex *);
extern void SND_CommandInit(void);
extern void SND_AlarmInit(void);

void SND_Init(void)
{
    if (gSndInitialized != 0) {
        return;
    }
    gSndInitialized = 1;
    OS_InitMutex(&gSndMutex);
    SND_CommandInit();
    SND_AlarmInit();
}

void SNDi_LockMutex(void)
{
    OS_LockMutex(&gSndMutex);
}

void SNDi_UnlockMutex(void)
{
    OS_UnlockMutex(&gSndMutex);
}
