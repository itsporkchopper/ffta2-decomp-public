#include "types.h"

extern struct { u8 pad[9]; u8 f9; } data_0212ee1e;

u8 func_0208890c(void)
{
    return data_0212ee1e.f9;
}
