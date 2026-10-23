#include "types.h"

typedef struct W {
    u8 pad[0x8c];
    void *f8c;
} W;

extern void func_020ca724(void *p, u32 b);

void func_020b48d4(W *w, u32 b)
{
    if (w == 0 || w->f8c == 0) {
        return;
    }
    func_020ca724(w->f8c, (u8)b);
}
