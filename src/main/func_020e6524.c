#include "types.h"
typedef struct {
    u8 pad[0x28];
    void *f28;
    u32 f2c;
} O;
extern u32 func_020e4f10(void *a, u32 n, u32 m, u32 v);
u32 func_020e6524(O *o, u32 a, u32 b)
{
    if (o == 0) {
        return 0xff;
    }
    return func_020e4f10(o->f28, o->f2c, a, b);
}
