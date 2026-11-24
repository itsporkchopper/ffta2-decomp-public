#include "types.h"
extern void func_0200f304(u32, u32);
extern void OS_LockCard(u32);
void func_0200f5d8(u32 a) {
    func_0200f304(a, 1);
    OS_LockCard(a);
}
