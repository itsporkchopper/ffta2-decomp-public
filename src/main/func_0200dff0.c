#include "types.h"

typedef struct {
    u8 pad[0x3a];
    u16 f3a;
} T;

extern T data_021209d0;

void func_0200dff0(u32 m)
{
    T *t = &data_021209d0;
    while (t->f3a & m) {
    }
}
