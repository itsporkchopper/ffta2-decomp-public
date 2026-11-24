#include "types.h"

typedef struct T {
    u8 pad[0x84];
    void *wait;
} T;

typedef struct { u32 w0, w4; T *owner; s32 count; } M;

extern struct { u32 w0; T *cur; } data_0211e9c8;

extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32);
extern void OS_SleepThread(void *);
extern void func_02007a90(T *, M *);

void func_02007974(M *m)
{
    u32 s = OS_DisableInterrupts();
    T *t = data_0211e9c8.cur;

    for (;;) {
        if (m->owner == 0) {
            m->owner = t;
            m->count++;
            func_02007a90(t, m);
            break;
        }
        if (m->owner == t) {
            m->count++;
            break;
        }
        t->wait = m;
        OS_SleepThread(m);
        t->wait = 0;
    }
    OS_RestoreInterrupts(s);
}
