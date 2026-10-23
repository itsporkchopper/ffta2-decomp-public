#include "types.h"

extern u8 *func_020bcb88(void);

u16 func_0208946c(void)
{
    return *(u16 *)(func_020bcb88() + 0xa);
}
