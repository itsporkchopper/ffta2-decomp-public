#include "types.h"
typedef struct {
    u8 pad[0x80];
    u32 b0 : 1;
    u32 b1 : 1;
    u32 b2 : 1;
    u32 b3 : 1;
    u32 b4 : 1;
    u32 b5 : 1;
} O;
void func_ov007_0213dd40(O *o, u32 b)
{
    if (o == 0) return;
    o->b5 = (b == 0);
}
