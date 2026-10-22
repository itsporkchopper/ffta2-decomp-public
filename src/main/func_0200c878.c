#include "types.h"

typedef struct { void *a; u32 b; } S;
typedef struct { u8 pad[0x18]; u32 f18; } B;

extern u8 data_02120974[];

S func_0200c878(B *b)
{
    S s;
    s.a = data_02120974;
    s.b = b->f18;
    return s;
}
