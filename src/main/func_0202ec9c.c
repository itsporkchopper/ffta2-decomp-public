#include "types.h"

typedef struct B { u8 pad[0x223]; u8 k; } B;
typedef struct A { u8 pad[0xc]; B *b; } A;

u32 func_0202ec9c(u8 *o)
{
    A *a = *(A **)(o + 0x104);
    B *b;
    if (a == 0) return 0;
    b = a->b;
    if (b == 0) return 0;
    switch (b->k) {
    case 0:
    case 1:
        return 0;
    case 7:
        return *(u16 *)((u8 *)a + 0x1e4);
    default:
        return *(u16 *)((u8 *)b + 0x226);
    }
}
