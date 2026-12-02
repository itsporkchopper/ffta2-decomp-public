#include "types.h"

typedef struct T {
    u8 pad0[0x64];
    u32 state;
} T;

typedef void (*Cb)(T *, T *);

extern struct {
    Cb cb0;
    u32 pad4;
    T **cur;
    u32 pad0c;
    u8 pad10[0x14];
    u16 f24;
    u16 f26;
    T *f28;
} gOsThreadState;
typedef struct { u16 f0; u8 pad2[10]; Cb cb; } P;
extern P gOsThreadInfo;

extern u32 OS_GetProcMode(void);
extern T *OS_SelectThread(void);
extern u32 OS_SaveContext(T *);
extern void OS_LoadContext(T *);

void OSi_RescheduleThread(void)
{
    P *threadInfo;
    T *prev;
    T *next;

    if (*(u32 *)((u8 *)&gOsThreadState + 4) != 0) {
        return;
    }
    threadInfo = &gOsThreadInfo;
    if (gOsThreadState.f26 != 0 || OS_GetProcMode() == 0x12) {
        threadInfo->f0 = 1;
        return;
    }
    prev = *gOsThreadState.cur;
    next = OS_SelectThread();
    if (prev == next || next == 0) {
        return;
    }
    if (prev->state != 2 && OS_SaveContext(prev) != 0) {
        return;
    }
    if (gOsThreadState.cb0 != 0) {
        gOsThreadState.cb0(prev, next);
    }
    if (threadInfo->cb != 0) {
        threadInfo->cb(prev, next);
    }
    gOsThreadState.f28 = next;
    OS_LoadContext(next);
}
