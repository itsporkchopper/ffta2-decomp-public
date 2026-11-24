#include "types.h"
typedef struct S S;
typedef struct N N;
struct N { u8 pad[0x18]; S *f18; };
struct S { N *a; S *b; };
typedef struct { u8 pad[0x18]; S s[4]; } O;
extern void SNDi_LockMutex(void);
extern void SNDi_UnlockMutex(void);
extern void DC_StoreRange(void *, u32);
void SND_DestroyBank(O *o) {
    S *m;
    s32 i;
    SNDi_LockMutex();
    m = o->s;
    i = 0;
    do {
        N *n = o->s[i].a;
        if (n != 0) {
            S *p = n->f18;
            if (m == p) {
                n->f18 = o->s[i].b;
                DC_StoreRange(n, 0x3c);
            } else {
                if (p != 0) {
                    do {
                        S *q = p->b;
                        if (m == q) break;
                        p = q;
                    } while (p != 0);
                }
                p->b = o->s[i].b;
                DC_StoreRange(p, 8);
            }
        }
        i++;
        m++;
    } while (i < 4);
    SNDi_UnlockMutex();
}
