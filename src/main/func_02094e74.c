#include "types.h"
extern u32 func_0206d88c();
extern u32 func_0206d7fc();
u32 func_02094e74(u32 a, s32 b)
{
    if (a == 0) return 0;
    switch (b) {
    case 0: return func_0206d88c() & 0x1f;
    case 1: return func_0206d7fc();
    default: return 0;
    }
}
