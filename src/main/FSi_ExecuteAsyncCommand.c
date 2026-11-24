#include "types.h"
typedef struct O O;
struct O { u8 pad0[8]; void *p; u32 flags; u32 f10; u8 pad14[4]; u8 q[1]; };
extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32);
extern void OS_WakeupThread(void *);
extern s32 FSi_TranslateCommand(O *, u32);
extern O *FSi_NextCommand(void *);
static inline BOOL fa(O *o) { switch (((volatile O *)o)->flags & 4) { default: return 1; case 0: return 0; } }
void FSi_ExecuteAsyncCommand(O *o) {
    void *p = o->p;
    if (o == 0) return;
    do {
        u32 irq = OS_DisableInterrupts();
        o->flags |= 0x40;
        if (fa(o)) {
            OS_WakeupThread(o->q);
            OS_RestoreInterrupts(irq);
            return;
        }
        o->flags |= 8;
        OS_RestoreInterrupts(irq);
        if (FSi_TranslateCommand(o, o->f10) == 6) return;
        o = FSi_NextCommand(p);
    } while (o != 0);
}
