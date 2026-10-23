#include "types.h"
typedef struct { u8 pad[0x3b]; u8 f3b; u8 f3c; } S;
extern S data_0212eed0;
void func_02091a04(u8 a, u8 b)
{
    data_0212eed0.f3b = a;
    data_0212eed0.f3c = b;
}
