#include "types.h"
extern struct { u8 pad[0x864]; u32 f864; } data_02130510;
extern void func_020ada80(void);
void func_020ab8b0(void) {
    data_02130510.f864 |= 0x40;
    func_020ada80();
}
