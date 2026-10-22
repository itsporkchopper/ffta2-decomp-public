#include "types.h"

extern u32 func_02008b2c(void);
extern void func_02008b40(u32 a);
extern u8 data_02124dbc[];
extern void func_0201a6fc(void *a, void *b);

void func_0201d50c(void *p)
{
    u32 r = func_02008b2c();
    func_0201a6fc(data_02124dbc, p);
    func_02008b40(r);
}
