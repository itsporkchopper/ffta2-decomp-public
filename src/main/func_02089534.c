#include "types.h"

typedef struct { u32 lo : 16; u32 hi : 16; } H;
extern H *func_020bca7c(void);

void func_02089534(u16 v)
{
    func_020bca7c()->hi = v;
}
