#include "types.h"

typedef struct T {
    u8 pad0[0x68];
    struct T *next;
    u32 pad6c;
    u32 prio;
} T;

extern struct { u8 pad[0x2c]; T *head; } data_0211e9a4;
extern T data_0211e9d8;

extern u32 func_02008b2c(void);
extern void func_02008b40(u32);
extern void func_02006d7c(T *);
extern void func_02006e24(void);

u32 func_02007414(T *t, u32 prio)
{
    T *c = data_0211e9a4.head;
    T *prev = 0;
    u32 s = func_02008b2c();

    while (c != 0 && c != t) {
        prev = c;
        c = c->next;
    }
    if (c == 0 || c == &data_0211e9d8) {
        func_02008b40(s);
        return 0;
    }
    if (c->prio != prio) {
        if (prev != 0) {
            prev->next = t->next;
        } else {
            data_0211e9a4.head = t->next;
        }
        t->prio = prio;
        func_02006d7c(t);
        func_02006e24();
    }
    func_02008b40(s);
    return 1;
}
