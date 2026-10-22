#include "types.h"

void func_0201a68c(void)
{
    void (**p)(void) = (void (**)(void))0x0211b970;

    while (p != 0 && *p != 0) {
        (*p)();
        p++;
    }
}
