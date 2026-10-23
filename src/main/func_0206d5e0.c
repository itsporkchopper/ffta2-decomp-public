#include "types.h"
typedef struct { u8 pad[0xc930]; u32 f930; } G;
extern G *func_020672ec(void);
void func_0206d5e0(s32 a)
{
    if (a != 0) {
        func_020672ec()->f930 |= 4;
    } else {
        func_020672ec()->f930 &= ~4;
    }
}
