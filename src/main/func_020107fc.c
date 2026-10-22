#include "types.h"
extern void CpuSet(void *, void *, u32);
extern u16 func_02006b38(void);
extern u8 data_0212138c[];
extern struct { u8 pad[6]; u16 f6; } data_02121388;
void func_020107fc(void) {
    u32 z = 0;
    CpuSet(&z, data_0212138c, 0x5000001);
    data_02121388.f6 = func_02006b38();
}
