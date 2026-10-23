#include "types.h"

typedef struct { u8 pad[8]; u32 f8; } G;
extern G data_021325e4;

u32 func_0210da74(void)
{
    return data_021325e4.f8;
}
