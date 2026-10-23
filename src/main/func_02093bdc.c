#include "types.h"
typedef struct { s32 f[8]; u16 h20; } G;
extern G data_0212ef38;
void func_02093bdc(u16 a)
{
    data_0212ef38.h20 = a;
}
