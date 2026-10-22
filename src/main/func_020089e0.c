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
extern u8 data_027e0000[];
extern u64 func_02008634(void);
extern void func_02006768(u32);
extern void func_020086d4(A *);
extern void func_020087b0(A *, u64);
void func_020089e0(void) {
    A *a;
    A *n;
    void (*fn)(u32);
    u64 now;
    *(vu16 *)0x04000106 = 0;
    func_02006768(0x10);
    ((u32 *)data_027e0000)[0xffe] |= 0x10;
    now = func_02008634();
    a = data_0211ed0c.head;
    if (a == 0) return;
    if (now < *(u64 *)&a->fire_lo) {
        func_020086d4(a);
        return;
    }
    n = a->next;
    data_0211ed0c.head = n;
    if (n == 0) {
        data_0211ed0c.tail = 0;
    } else {
        n->prev = 0;
    }
    fn = a->fn;
    if (*(u64 *)&a->per_lo == 0) {
        a->fn = 0;
    }
    if (fn != 0) {
        fn(a->arg);
    }
    if (*(u64 *)&a->per_lo != 0) {
        a->fn = fn;
        func_020087b0(a, 0);
    }
    if (data_0211ed0c.head != 0) {
        func_020086d4(data_0211ed0c.head);
    }
}
