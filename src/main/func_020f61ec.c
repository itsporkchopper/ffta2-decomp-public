#include "types.h"
typedef struct { u8 pad[0x3390]; u16 lo : 13; u16 a : 1; u16 b : 1; u16 c : 1; } S;
extern S *func_02083330();
u32 func_020f61ec(void)
{
    return func_02083330()->lo;
}
