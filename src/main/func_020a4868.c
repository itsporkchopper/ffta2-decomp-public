#include "types.h"
extern char data_0211d15c[];
extern struct { u32 pad[3]; u32 f; } data_0212f27c;
extern u32 func_020a3f8c(char *a, u32 b, u32 c);
void func_020a4868(void)
{
    data_0212f27c.f = func_020a3f8c(data_0211d15c, 0, 1);
}
