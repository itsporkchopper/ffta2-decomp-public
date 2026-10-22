#include "types.h"
extern u32 func_02008b2c(void);
extern void func_02008b40(u32);
extern void func_0200a5a8(u32);
void func_0200a3f4(u32 a, u32 b) {
    u32 s = func_02008b2c();
    func_0200a5a8(b);
    func_02008b40(s);
}
