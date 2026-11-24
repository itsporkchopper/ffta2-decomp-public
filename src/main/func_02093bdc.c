#include "types.h"
typedef struct { s32 f[8]; u16 h20; } G;
extern G gEventResources;
void func_02093bdc(u16 a)
{
    gEventResources.h20 = a;
}
