#include "types.h"
extern void func_0200f388(u32, u32);
extern void OS_UnlockCard(void);
void func_0200f5f4(u32 a) {
    OS_UnlockCard();
    func_0200f388(a, 1);
}
