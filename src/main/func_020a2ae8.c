#include "types.h"
extern struct { u8 pad[0x20]; u32 f20, f24, f28, f2c; } data_0212f27c;
extern void func_02042460(u32, u32);
void func_020a2ae8(u32 a) {
    if (data_0212f27c.f20 != 0) {
        func_02042460(data_0212f27c.f20, a);
    }
}
