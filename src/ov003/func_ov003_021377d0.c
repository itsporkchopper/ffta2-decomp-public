#include "types.h"

typedef struct G { u8 pad[0x254]; u32 arr[32]; } G;
extern G *data_ov003_0213f0a0;
extern void func_ov003_021371ec(u32 p);

void func_ov003_021377d0(void)
{
    s32 i = 0;
    u32 z = 0;
    goto cond;
body:
    func_ov003_021371ec(data_ov003_0213f0a0->arr[i]);
    data_ov003_0213f0a0->arr[i] = z;
    i++;
cond:
    if (i < *(s32 *)((u8 *)data_ov003_0213f0a0 + 0x2d4)) goto body;
    *(s32 *)((u8 *)data_ov003_0213f0a0 + 0x2d4) = 0;
}
