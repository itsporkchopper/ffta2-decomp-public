#include "types.h"
typedef struct S S;
typedef struct N N;
struct N { u8 pad[0x18]; S *f18; };
struct S { N *a; S *b; };
typedef struct { u8 pad[0x18]; S s[4]; } O;
extern void func_02009df0(void);
extern void func_02009e04(void);
extern void func_02007b60(void *, u32);
void func_0200a7f8(O *o) {
    S *m;
    s32 i;
    func_02009df0();
    m = o->s;
    i = 0;
    do {
        N *n = o->s[i].a;
        if (n != 0) {
            S *p = n->f18;
            if (m == p) {
                n->f18 = o->s[i].b;
                func_02007b60(n, 0x3c);
            } else {
                if (p != 0) {
                    do {
                        S *q = p->b;
                        if (m == q) break;
                        p = q;
                    } while (p != 0);
                }
                p->b = o->s[i].b;
                func_02007b60(p, 8);
            }
        }
        i++;
        m++;
    } while (i < 4);
    func_02009e04();
}
