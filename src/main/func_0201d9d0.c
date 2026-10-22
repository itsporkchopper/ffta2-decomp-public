#include "types.h"

typedef struct T {
    s16 id; s8 st; s8 type; s8 pause; u8 f5; u8 f6; u8 pad7;
    u32 f8; u32 fc; void (*f10)(struct T *); struct T *next; u32 f18;
    u8 ctx[0x28];
    void (*f44)(struct T *); void (*f48)(struct T *); s32 f4c;
} T;
extern T *data_02125a28;
extern T *data_02125a2c;
extern s32 func_0201de84(void *a, void *b);
extern void func_0201f188(T *t);

#pragma opt_lifetimes off
void func_0201d9d0(void)
{
    u8 buf[0x28];
    T *next;
    T *prev;
    s32 run;
    T *t;
    t = data_02125a28;
    goto c1;
b1:
    run = 1;
    if (t->st != 0) run = 0;
    if (t->pause != 0) run = 0;
    if (run == 0) goto nx;
    switch (t->type) {
    case 0:
        data_02125a2c = t;
        t->f10(t);
        break;
    case 1:
        t->f4c--;
        if (t->f4c > 0) break;
        data_02125a2c = t;
        if (t->f44 != 0) t->f44(t);
        t->f4c = func_0201de84(buf, t->ctx);
        if (t->f4c <= 0) t->st = 1;
        if (t->f48 != 0) t->f48(t);
        break;
    }
nx:
    t = t->next;
c1:
    if (t != 0) goto b1;
    prev = 0;
    t = data_02125a28;
    data_02125a2c = 0;
    goto c2;
b2:
    if (t->st == 1) {
        if (t == data_02125a28) {
            next = t->next;
            prev = 0;
            data_02125a28 = next;
        } else {
            prev->next = t->next;
            next = t->next;
        }
        func_0201f188(t);
    } else {
        next = t->next;
        prev = t;
    }
    t = next;
c2:
    if (t != 0) goto b2;
}
