#pragma opt_propagation off
#include "types.h"
extern struct { u8 pad[0x6d7]; u8 f6d7; u8 f6d8; u8 f6d9; u8 f6da; } data_02130510;
extern void func_020a5a88(void);
void func_020adbf4(u8 a) {
    u8 t = 0xc0;
    data_02130510.f6d7 = a;
    data_02130510.f6d8 = 0xc8;
    data_02130510.f6da = t;
    data_02130510.f6d9 = t - 0xc1;
    func_020a5a88();
}
