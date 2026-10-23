#include "types.h"
extern struct { u8 pad[0x76e]; u8 f76e; } data_02130510;
extern u8 data_02130c80[];
extern void func_02009594(void *, s32, s32);
void func_020adf88(void) {
    data_02130510.f76e = 0;
    func_02009594(data_02130c80, 0, 0xf0);
}
