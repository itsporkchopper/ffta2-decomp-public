#include "types.h"
extern u8 *func_020bd270(void);
u32 EventScript_QueryCurrency(void)
{
    return *(u32 *)(func_020bd270() + 0x25dc);
}
