#include "types.h"
typedef struct N N;
struct N { N *a; N *b; };
typedef struct { u8 pad[0x18]; N *f18; } O;
extern void SNDi_LockMutex(void);
extern void SNDi_UnlockMutex(void);
extern void DC_StoreRange(void *, u32);
void SND_DestroyWaveArc(O *o) {
    N *p;
    SNDi_LockMutex();
    p = o->f18;
    if (p != 0) {
        do {
            N *n = p->b;
            p->a = 0;
            p->b = 0;
            DC_StoreRange(p, 8);
            p = n;
        } while (p != 0);
    }
    SNDi_UnlockMutex();
}
