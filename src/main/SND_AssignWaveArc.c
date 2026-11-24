#include "types.h"
typedef struct S S;
typedef struct N N;
struct N { u8 pad[0x18]; S *f18; };
struct S { N *a; S *b; };
typedef struct { u8 pad[0x18]; S s[4]; } O;
extern void SNDi_LockMutex(void);
extern void SNDi_UnlockMutex(void);
extern void DC_StoreRange(void *, u32);
void SND_AssignWaveArc(O *o, u32 i, N *n) {
    SNDi_LockMutex();
    if (o->s[i].a != 0) {
        S *p;
        if (n == o->s[i].a) {
            SNDi_UnlockMutex();
            return;
        }
        p = o->s[i].a->f18;
        if (&o->s[i] == p) {
            o->s[i].a->f18 = o->s[i].b;
            DC_StoreRange(o->s[i].a, 0x3c);
        } else {
            if (p != 0) {
                do {
                    S *q = p->b;
                    if (&o->s[i] == q) break;
                    p = q;
                } while (p != 0);
            }
            p->b = o->s[i].b;
            DC_StoreRange(p, 8);
        }
    }
    {
        S *x = n->f18;
        n->f18 = &o->s[i];
        o->s[i].b = x;
        o->s[i].a = n;
    }
    SNDi_UnlockMutex();
    DC_StoreRange(o, 0x3c);
    DC_StoreRange(n, 0x3c);
}
