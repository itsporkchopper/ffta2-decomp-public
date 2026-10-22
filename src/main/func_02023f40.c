#include "types.h"

typedef struct {
    u32 a;
    u32 b;
    u8 c;
    u8 pad[3];
    u32 d;
    u32 e;
} G;

extern G data_02127f14;
extern u32 func_020236b4(u32);

u32 func_02023f40(void)
{
    return func_020236b4(data_02127f14.b);
}
