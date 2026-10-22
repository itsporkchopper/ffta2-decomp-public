#include "types.h"

typedef struct T {
    u8 pad0[0x64];
    u32 state;
    u8 pad68[0x10];
    u32 f78;
    u32 f7c;
    u32 f80;
} T;

typedef struct { T *head; T *tail; } L;

extern u32 func_02008b2c(void);
extern T *func_02006cc4(L *);
extern void func_02006e24(void);
extern void func_02008b40(u32);

void func_02007324(L *l)
{
    u32 s = func_02008b2c();
    T *t;

    if (l->head != 0) {
        if (l->head != 0) {
            do {
                t = func_02006cc4(l);
                t->state = 1;
                t->f78 = 0;
                t->f80 = 0;
                t->f7c = 0;
            } while (l->head != 0);
        }
        l->tail = 0;
        l->head = 0;
        func_02006e24();
    }
    func_02008b40(s);
}
