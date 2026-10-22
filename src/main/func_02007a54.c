#include "types.h"

typedef struct { u32 w0, w4, w8, wc; } M;
typedef struct T {
    u8 pad[0x88];
    u32 head;
} T;

extern M *func_02006d4c(void *);
extern void func_02007324(void *);

void func_02007a54(T *t)
{
    if (t->head == 0) {
        return;
    }
    do {
        M *m = func_02006d4c(&t->head);
        m->wc = 0;
        m->w8 = 0;
        func_02007324(m);
    } while (t->head != 0);
}
