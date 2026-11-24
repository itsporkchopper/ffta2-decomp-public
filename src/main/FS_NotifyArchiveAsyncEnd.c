#include "types.h"

typedef struct P {
    u8 pad0[0x14];
    u32 f14;
} P;

typedef struct O {
    u8 pad0[0xc];
    u8 fc[0x10];
    u32 f1c;
    u8 pad20[4];
    P *f24;
} O;

extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32);
extern void OS_WakeupThread(void *);
extern void FSi_ReleaseCommand(P *, u32);
extern u32 FSi_NextCommand(O *);
extern void FSi_ExecuteAsyncCommand(u32);

static inline BOOL has(u32 v, u32 m)
{
    switch (v & m) {
    default:
        return 1;
    case 0:
        return 0;
    }
}

void FS_NotifyArchiveAsyncEnd(O *o, u32 v)
{
    u32 r;
    if (has(o->f1c, 0x100)) {
        P *q = o->f24;
        o->f1c &= ~0x100;
        FSi_ReleaseCommand(q, v);
        r = FSi_NextCommand(o);
        if (r == 0) {
            return;
        }
        FSi_ExecuteAsyncCommand(r);
        return;
    } else {
        P *p = o->f24;
        u32 s = OS_DisableInterrupts();
        p->f14 = v;
        o->f1c &= ~0x200;
        OS_WakeupThread(o->fc);
        OS_RestoreInterrupts(s);
    }
}
