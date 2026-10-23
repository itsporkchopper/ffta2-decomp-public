#include "types.h"
typedef struct { u8 pad[0xc930]; u32 f930; } G;
extern G *func_020672ec(void);
BOOL func_0206d61c(void)
{
    return (func_020672ec()->f930 & 4) != 0;
}
