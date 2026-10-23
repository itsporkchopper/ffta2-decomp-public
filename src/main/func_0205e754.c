#include "types.h"

extern u32 func_02062378(void *o, u32 a, u32 b);
extern void func_0205e698(void *o, u32 a, u32 b, u32 c, u32 d);

void func_0205e754(void *o, u32 a, u32 b, u32 c)
{
    func_0205e698(o, func_02062378(o, a, 0), a, b, c);
    func_0205e698(o, func_02062378(o, a, 1), a, b, c);
}
