#include "types.h"
typedef struct N { u8 pad[0x18]; u32 f18; void (*f1c)(struct N *); } N;
extern N *data_0212ef14;
extern void func_02092dbc(N *);
extern void func_02092638(N *);
void func_020931d0(void)
{
    goto cond;
body:
    data_0212ef14->f18 |= 4;
    func_02092dbc(data_0212ef14);
    data_0212ef14->f18 |= 1;
    data_0212ef14->f18 &= ~4;
    if (data_0212ef14->f1c != 0) data_0212ef14->f1c(data_0212ef14);
    func_02092638(data_0212ef14);
cond:
    if (data_0212ef14 != 0) goto body;
}
