#include "types.h"

extern void func_0201eb1c(void);
extern void func_020ca4e4(void);
extern void func_0201e698(void *a, void *b, u32 c, u32 d, u32 e, u32 f, u32 g);

typedef struct { u8 pad[0xc]; void (*fn)(u32 a); } O;

void func_0210dd04(O *o, void *b)
{
    func_0201eb1c();
    func_020ca4e4();
    func_0201e698(o, b, 0x40, 0, 8, 0, 0);
    for (;;) {
        o->fn(1);
    }
}
