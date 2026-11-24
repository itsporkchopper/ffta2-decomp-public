#include "types.h"

void __call_static_initializers(void)
{
    void (**p)(void) = (void (**)(void))0x0211b970;

    while (p != 0 && *p != 0) {
        (*p)();
        p++;
    }
}
