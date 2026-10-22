#include "types.h"
typedef struct { u8 pad[0x3a]; vu16 f3a; } T;
extern T data_021209d0;
void func_0200dff0(u32 m)
{
    while (data_021209d0.f3a & m) {}
}
