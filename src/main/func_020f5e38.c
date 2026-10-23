#include "types.h"
typedef struct { u8 pad[0x13c2]; u8 f; } S;
extern S *func_020bca7c();
u8 func_020f5e38(void)
{
    return func_020bca7c()->f;
}
