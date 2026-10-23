#include "types.h"

typedef struct {
    u32 f0;
    u32 f4[2];
    u32 pad;
    u32 f10;
} G;

extern G *data_02128fac;
extern void func_0208610c(u32 a);

void func_020416c8(void)
{
    u8 i;
    if (data_02128fac == 0) {
        return;
    }
    i = 0;
    goto cond;
body:
    if (data_02128fac->f4[i] != 0) {
        func_0208610c(data_02128fac->f4[i]);
    }
    i = i + 1;
cond:
    if (i < 2) goto body;
    if (data_02128fac->f10 != 0) {
        func_0208610c(data_02128fac->f10);
    }
    func_0208610c((u32)data_02128fac);
    data_02128fac = 0;
}
