#include "types.h"

extern u8 *func_020bcb88(void);

void EventScript_SetSelectedMapId(u16 v)
{
    *(u16 *)(func_020bcb88() + 0xa) = v;
}
