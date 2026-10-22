#include "types.h"

extern u8 data_0212199c[];
extern void *func_0201a890(void *l, u32 addr);

void *func_0201a9b4(u32 addr)
{
    return func_0201a890(data_0212199c, addr);
}
