#include "types.h"

extern struct { u8 pad[0x28]; void *a[4]; } *data_021289dc;
extern void func_02038e5c(void);
extern void func_0202532c(void *);

void func_02038f6c(void)
{
    s32 i;
    s32 z;
    func_02038e5c();
    i = 0;
    z = i;
    goto cond;
body:
    if (data_021289dc->a[i] != 0) {
        func_0202532c(data_021289dc->a[i]);
        data_021289dc->a[i] = (void *)z;
    }
    i++;
cond:
    if (i < 4) goto body;
}
