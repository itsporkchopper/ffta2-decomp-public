#include "types.h"

typedef struct {
    u32 a, b;
} E;
extern E *func_0201eec0(u32 n);
extern u32 func_0201af68(u32 a, u32 b);

u32 func_0201f1bc(u32 a)
{
    return func_0201af68(func_0201eec0(a)->b, 0x20);
}
