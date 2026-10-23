#include "types.h"

typedef struct { u8 pad[0x72]; u16 h72; } A;

void func_020c9f0c(A *a)
{
    a->h72 += 1;
    a->h72 &= 1;
}
