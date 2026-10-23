#include "types.h"

typedef struct P {
    struct P *next;
    u8 pad[0x3c - 4];
} P;

typedef struct {
    u8 pad[0x5fa4];
    P *fa4;
} G;

typedef struct {
    u8 b[0x44];
} E;

void func_0203e404(u32 a, G *g)
{
    P *p;
    s32 j;
    for (p = g->fa4; p != 0; p = p->next) {
        for (j = 0; j < *(s16 *)((u8 *)p + 0x140); j++) {
            u32 *q = (u32 *)((u8 *)p + 0x3c + j * 0x44);
            if (a == *q) *q = 0;
        }
    }
}
