#include "types.h"

extern u32 data_0211ec20;

extern u32 func_02007dd4(u32);
extern u32 func_02007eb8(u32);
extern void func_02007f60(u32, u32);
extern void func_02007f74(u32, u32);

void func_02007c3c(void)
{
    if (data_0211ec20 != 0) {
        return;
    }
    data_0211ec20 = 1;
    func_02007f60(0, func_02007dd4(0));
    func_02007f74(0, func_02007eb8(0));
    func_02007f74(2, 0);
    func_02007f60(2, 0);
    func_02007f60(3, func_02007dd4(3));
    func_02007f74(3, func_02007eb8(3));
    func_02007f60(4, func_02007dd4(4));
    func_02007f74(4, func_02007eb8(4));
    func_02007f60(5, func_02007dd4(5));
    func_02007f74(5, func_02007eb8(5));
    func_02007f60(6, func_02007dd4(6));
    func_02007f74(6, func_02007eb8(6));
}
