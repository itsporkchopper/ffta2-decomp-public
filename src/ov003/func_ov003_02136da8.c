#include "types.h"

typedef struct G { u8 pad[0x8470]; void *p8470; } G;
extern G *data_ov003_0213f0a0;
extern void *func_02098ea4(u32 a);
extern s32 func_02042268(void *a);
extern void func_02042460(void *a, u32 b);

void func_ov003_02136da8(u32 *a, u32 b)
{
    if (data_ov003_0213f0a0->p8470 == 0) {
        data_ov003_0213f0a0->p8470 = func_02098ea4(b);
        for (;;) {
            if (func_02042268(data_ov003_0213f0a0->p8470) != 0) break;
            ((void (*)(u32))a[3])(1);
        }
    }
    func_02042460(data_ov003_0213f0a0->p8470, 0);
}
