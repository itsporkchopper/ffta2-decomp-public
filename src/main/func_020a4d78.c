#include "types.h"
typedef struct { u16 f0; u16 pad; void *f4; void *f8; void *fc; void *f10; void *f14; void *f18; void *f1c; } G;
extern G data_0212f27c;
extern char data_0211d1a8[], data_0211d1c4[], data_0211d1e4[], data_0211d204[];
extern void *func_020a3f8c(char *a, u32 b, u32 c);
extern u32 func_0201f1a4(void *p);
void func_020a4d78(void)
{
    if (data_0212f27c.f8 != 0) return;
    data_0212f27c.f8 = func_020a3f8c(data_0211d1a8, 0, 1);
    data_0212f27c.f14 = func_020a3f8c(data_0211d1c4, 0, 1);
    data_0212f27c.f18 = func_020a3f8c(data_0211d1e4, 0, 1);
    data_0212f27c.f1c = func_020a3f8c(data_0211d204, 0, 1);
    data_0212f27c.f0 = func_0201f1a4(data_0212f27c.f8) >> 1;
}
