#include "types.h"

typedef struct {
    u8 pad[0x9c];
    u32 f9c;
    void *fa0;
} O;

extern void func_020dd2e4(void *h);

void func_020dd620(O *o)
{
    if (o == 0 || o->fa0 == 0) {
        return;
    }
    func_020dd2e4(o->fa0);
    o->fa0 = 0;
    o->f9c = 0;
}
