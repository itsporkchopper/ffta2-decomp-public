#include "types.h"

typedef struct { u8 pad[0xb4]; void (*destructor)(u32); } T;

extern struct { u8 pad[8]; T **currentThreadPtr; } data_0211e9a4;

extern void OS_DisableInterrupts(void);
extern void OSi_ExitThread_Destroy(void);

void OSi_ExitThread(u32 arg)
{
    T *currentThread = *data_0211e9a4.currentThreadPtr;
    void (*destructor)(u32) = currentThread->destructor;

    if (destructor != 0) {
        currentThread->destructor = 0;
        destructor(arg);
        OS_DisableInterrupts();
    }
    OSi_ExitThread_Destroy();
}
