#include "types.h"

typedef struct T {
    u8 pad0[0x64];
    u32 state;
    u8 pad68[0x10];
    u32 f78;
    u32 f7c;
    u32 f80;
} T;

typedef struct { T *head; T *tail; } L;

extern u32 OS_DisableInterrupts(void);
extern T *OSi_RemoveLinkFromQueue(L *);
extern void OSi_RescheduleThread(void);
extern void OS_RestoreInterrupts(u32);

void OS_WakeupThread(L *l)
{
    u32 savedInterrupts = OS_DisableInterrupts();
    T *thread;

    if (l->head != 0) {
        if (l->head != 0) {
            do {
                thread = OSi_RemoveLinkFromQueue(l);
                thread->state = 1;
                thread->f78 = 0;
                thread->f80 = 0;
                thread->f7c = 0;
            } while (l->head != 0);
        }
        l->tail = 0;
        l->head = 0;
        OSi_RescheduleThread();
    }
    OS_RestoreInterrupts(savedInterrupts);
}
