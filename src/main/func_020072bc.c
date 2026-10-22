#include "types.h"

typedef struct { u8 pad[0xb0]; u32 fb0; } T;

extern void func_02008948();

void func_020072bc(T *t)
{
    if (t->fb0 == 0) {
        return;
    }
    func_02008948();
}
