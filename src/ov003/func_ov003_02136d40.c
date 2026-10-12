#include "types.h"

typedef struct G { u8 pad[0x8470]; void *p8470; } G;
extern G *data_ov003_0213f0a0;
extern void func_02042534(void *a, u32 b, u32 c);
extern void func_020423a0(void *a);

void func_ov003_02136d40(u32 *a, u32 b)
{
    if (data_ov003_0213f0a0->p8470 == 0) return;
    func_02042534(data_ov003_0213f0a0->p8470, b, 0);
    ((void (*)(u32))a[3])(b);
    func_020423a0(data_ov003_0213f0a0->p8470);
    data_ov003_0213f0a0->p8470 = 0;
}
