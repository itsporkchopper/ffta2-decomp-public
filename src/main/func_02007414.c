#include "types.h"

typedef struct T {
    u8 pad0[0x68];
    struct T *next;
    u32 pad6c;
    u32 prio;
} T;

extern struct { u8 pad[0x2c]; T *head; } data_0211e9a4;
extern T data_0211e9d8;

extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32);
extern void func_02006d7c(T *);
extern void OSi_RescheduleThread(void);

u32 func_02007414(T *t, u32 prio)
{
    T *c = data_0211e9a4.head;
    T *prev = 0;
    u32 s = OS_DisableInterrupts();

    while (c != 0 && c != t) {
        prev = c;
        c = c->next;
    }
    if (c == 0 || c == &data_0211e9d8) {
        OS_RestoreInterrupts(s);
        return 0;
    }
    if (c->prio != prio) {
        if (prev == 0) {
            data_0211e9a4.head = t->next;
        } else {
            prev->next = t->next;
        }
        t->prio = prio;
        func_02006d7c(t);
        OSi_RescheduleThread();
    }
    OS_RestoreInterrupts(s);
    return 1;
}
