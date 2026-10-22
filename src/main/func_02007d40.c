#include "types.h"

extern struct { u32 w0; u32 w4; } data_0211ec20;

extern u32 func_02007dd4(u32);
extern u32 func_02007eb8(u32);
extern void func_02007f60(u32, u32);
extern void func_02007f74(u32, u32);
extern u32 func_02007748(void);
extern void func_02008304(u32);
extern void func_0200830c(u32);

void func_02007d40(void)
{
    func_02007f60(2, func_02007dd4(2));
    func_02007f74(2, func_02007eb8(2));
    if (data_0211ec20.w4 != 0) {
        if ((func_02007748() & 3) != 1) {
            return;
        }
    }
    func_02008304(0x200002b);
    func_0200830c(0x23e0021);
}
