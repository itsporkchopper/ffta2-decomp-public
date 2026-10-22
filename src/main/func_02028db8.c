#include "types.h"

extern void *func_02030214(s32 a, s32 b);
extern void func_02009594(void *p, s32 v, s32 n);

typedef struct { void *p; } G;
extern G *data_02128b64;

void func_02028db8(void)
{
    data_02128b64->p = func_02030214(0x80, 0);
    func_02009594(data_02128b64->p, 0, 0x80);
}
