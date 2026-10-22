#include "types.h"

typedef struct {
    u8 pad[0x18];
    u32 f18;
    void (*f1c)(u32, u32);
    u32 f20;
} T;

extern T data_02120a0c;

void func_0200e08c(u32 a)
{
    void (*cb)(u32, u32) = data_02120a0c.f1c;
    u32 x = data_02120a0c.f18;
    u32 y = data_02120a0c.f20;
    if (x != 0) {
        data_02120a0c.f18 = 0;
    }
    if (cb == 0) {
        return;
    }
    data_02120a0c.f1c = 0;
    cb(a, y);
}
