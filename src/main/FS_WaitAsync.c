#include "types.h"

typedef struct O {
    u8 pad0[0xc];
    u32 fc;
    u32 f10;
    u32 f14;
    u8 f18[4];
} O;

extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32);
extern void OS_SleepThread(void *);
extern BOOL FSi_ExecuteSyncCommand(O *);

static inline BOOL has(u32 v, u32 m)
{
    switch (v & m) {
    default:
        return 1;
    case 0:
        return 0;
    }
}

BOOL FS_WaitAsync(O *o)
{
    u32 s;
    u32 r5 = 0;
    s = OS_DisableInterrupts();

    if (has(o->fc, 1)) {
        r5 = (((volatile O *)o)->fc & 0x44) == 0;
        if (r5) {
            o->fc |= 4;
            do {
                OS_SleepThread(o->f18);
            } while (!(o->fc & 0x40));
        } else {
            do {
                OS_SleepThread(o->f18);
            } while (has(o->fc, 1));
        }
    }
    OS_RestoreInterrupts(s);
    if (r5) {
        return FSi_ExecuteSyncCommand(o);
    }
    return o->f14 == 0;
}
