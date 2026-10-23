#include "types.h"
typedef struct { u8 pad[0x20]; u32 f : 1; } E;
typedef struct {
    u8 p0[0x270];
    u32 : 2; u32 fl : 1;
    u32 pad1;
    E *a[128];
    E *b[128];
    u8 p2[0x68c - 0x674 + 0 - 0];
} O;
extern void func_0204cc08(s32 v);
void func_02052f38(u8 *o, s32 v)
{
    s32 i;
    if (((O *)o)->fl == 0 || v != 1) {
    }
}
