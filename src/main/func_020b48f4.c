#include "types.h"

typedef struct W {
    u8 pad[0xc4];
    u32 pad0 : 4;
    u32 flag : 1;
    u32 rest : 27;
} W;

extern void func_020b48d4(W *w, u8 b);

void func_020b48f4(W *w, u8 b)
{
    if (w != 0) {
        w->flag = b;
    }
    func_020b48d4(w, b);
}
