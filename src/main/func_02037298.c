#include "types.h"

typedef struct {
    u8 pad[0x10];
    u16 n10, n12, n14;
    u16 fl : 1;
    u32 p18;
} N;
extern void func_02030454(u32);

void func_02037298(N *n) {
    if (n->fl == 0 && n->p18 != 0) func_02030454(n->p18);
    n->p18 = 0;
    n->n10 = 0;
    n->n12 = 0;
    n->n14 = 0;
    n->fl = 0;
}
