#include "types.h"

typedef struct { u8 a, b; } G;
extern G data_021325e4;

u8 func_0210cf7c(void)
{
    data_021325e4.b = data_021325e4.b * 5 + 1;
    return data_021325e4.b;
}
