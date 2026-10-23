#include "types.h"

typedef struct { u32 f0; u32 f4; u8 *f8; } H;
extern H data_02132400;
extern void func_020b1cfc(u32, u32, void *, u32);
extern void func_0210624c(void);

void func_0210641c(void)
{
    if (data_02132400.f0 != 0) return;
    func_020b1cfc(0, 0xa8, func_0210624c, 0);
}
