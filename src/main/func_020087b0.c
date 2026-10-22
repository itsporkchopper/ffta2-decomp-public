#include "types.h"
typedef struct A {
    void (*fn)(u32);
    u32 arg;
    u32 pad[1];
    u32 fire_lo, fire_hi;
    struct A *prev;
    struct A *next;
    u32 per_lo, per_hi;
    u32 st_lo, st_hi;
} A;
extern struct { u32 pad; A *head; A *tail; } data_0211ed0c;
extern u64 func_02008634(void);
extern u64 func_02019cf4(u64, u64);
extern void func_020086d4(A *);
#define P(a) (*(u64 *)&(a)->per_lo)
#define F(a) (*(u64 *)&(a)->fire_lo)
#define S(a) (*(u64 *)&(a)->st_lo)
void func_020087b0(A *a, u64 t) {
    A *p;
    if (P(a) != 0) {
        u64 now = func_02008634();
        t = S(a);
        if (t < now) {
            u64 per = P(a);
            u64 q = func_02019cf4(now - t, per);
            t += per * (q + 1);
        }
    }
    F(a) = t;
    p = data_0211ed0c.head;
    if (p != 0) {
        do {
            s64 d = t - F(p);
            if (d < 0) {
                a->prev = p->prev;
                p->prev = a;
                a->next = p;
                if (a->prev != 0) {
                    a->prev->next = a;
                    return;
                }
                data_0211ed0c.head = a;
                func_020086d4(a);
                return;
            }
            p = p->next;
        } while (p != 0);
    }
    a->next = 0;
    p = data_0211ed0c.tail;
    data_0211ed0c.tail = a;
    a->prev = p;
    if (a->prev != 0) {
        a->prev->next = a;
        return;
    }
    data_0211ed0c.tail = a;
    data_0211ed0c.head = a;
    func_020086d4(a);
}
