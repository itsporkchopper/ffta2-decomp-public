#include "types.h"

typedef struct T {
    u8 pad0[0x64];
    u32 state;
    struct T *next;
} T;

extern struct { u8 pad[0x2c]; T *head; } data_0211e9a4;

T *func_020073b4(void)
{
    T *t = data_0211e9a4.head;

    while (t != 0 && t->state != 1) {
        t = t->next;
    }
    return t;
}
