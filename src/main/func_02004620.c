#include "types.h"
extern u16 data_0211e8fc;
extern u32 func_02004430(u16 *);
u32 func_02004620(void) {
    *(vu32 *)0x04001000 &= ~0x80000000;
    return func_02004430(&data_0211e8fc);
}
