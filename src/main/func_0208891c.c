#include "types.h"

extern struct { u8 pad[9]; u8 f9; } data_0212ee1e;
extern void func_020a2a64(s32 a);
extern void func_020a2a08(s32 a);
extern void func_020cad6c(s32 a, s32 b);

s32 func_0208891c(void)
{
    if (data_0212ee1e.f9 != 0) {
        return 0;
    }
    func_020a2a64(4);
    func_020a2a08(2);
    func_020cad6c(3, -1);
    func_020cad6c(2, -1);
    func_020cad6c(0x15, -1);
    func_020cad6c(5, -1);
    func_020cad6c(0x14, -1);
    data_0212ee1e.f9 = 1;
    return 1;
}
