#include "types.h"
typedef struct { u8 p0[0x6cc]; s32 f6cc; } G;
extern G data_02130510;
extern u8 data_02130bdc[];
extern void func_0205361c(void *p);
extern void func_020a6b64(u32 v);
void func_020a6ba0(void)
{
    if (data_02130510.f6cc != -1) func_0205361c(data_02130bdc);
    func_020a6b64(0);
}
