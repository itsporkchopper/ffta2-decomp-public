#include "types.h"

typedef struct N {
    struct N *next;
} N;

typedef struct W {
    u8 pad[0x25a0];
    N *head;
} W;

extern s32 func_02059668(N *);
extern void *func_0205d820(N *);
extern s32 func_020635d0(void *, s32);
extern void func_0205e974(N *, s32);
extern void func_02059694(N *, s32);
extern void func_0205967c(N *, s32);
extern void func_0205b9cc(W *, N *, s32, s32);

void func_0205b930(W *w)
{
    s32 z = 0;
    N *p = w->head;
    goto lc;
lb:
    if (func_02059668(p) != 0 && func_020635d0(func_0205d820(p), 0xe) == 0) {
        func_0205e974(p, z);
        func_02059694(p, 1);
        func_0205967c(p, 0);
        func_0205b9cc(w, p, 0x10, 0);
    }
    p = p->next;
lc:
    if (p != 0) goto lb;
}
