#include "types.h"

extern struct { u32 a; u32 b; } data_02120958;
extern void func_0200c6d8(void);

void func_0200c120(void)
{
    if (data_02120958.a != 0) {
        return;
    }
    data_02120958.a = 1;
    func_0200c6d8();
}
