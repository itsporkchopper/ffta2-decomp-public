#include "types.h"
typedef struct { u8 pad[0x3b]; u8 f3b; u8 f3c; } S;
extern S data_0212eed0;
void func_020919dc(u8 *a, u8 *b)
{
    if (a != 0) *a = data_0212eed0.f3b;
    if (b != 0) *b = data_0212eed0.f3c;
}
