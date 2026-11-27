#include "types.h"
extern u8 gOsIrqHandlerTable[];
extern char abs_00000400[];
void OS_SetIrqStackChecker(void)
{
    u32 b = (u32)gOsIrqHandlerTable;
    ((u32 *)b)[0xfdf] = 0xfddb597d;
    *(u32 *)(b + 0x3f80 - (u32)abs_00000400) = 0x7bf9dd5b;
}
