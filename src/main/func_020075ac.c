#include "types.h"

extern void func_02008b18(void);
extern void OS_Halt(void);

void func_020075ac(void)
{
    func_02008b18();
    for (;;) {
        OS_Halt();
    }
}
