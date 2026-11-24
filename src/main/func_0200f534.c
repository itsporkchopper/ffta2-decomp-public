#include "types.h"
extern u32 func_0200f524(void);
extern void OS_Terminate(void);
void func_0200f534(void) {
    if (func_0200f524() == 0) {
        OS_Terminate();
    }
}
