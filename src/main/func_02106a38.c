#include "types.h"

typedef struct { u16 f0; u16 f2; } R;
extern R *func_020cb850(void);

s32 func_02106a38(u32 a)
{
    if (a >= 0x41) return 0;
    if (func_020cb850()->f0 != 0) return 1;
    return 0;
}
