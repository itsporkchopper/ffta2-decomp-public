#include "types.h"
typedef struct { u8 pad[0xc0]; void *f0c0; } H;
extern const char data_0211c50c[];
extern void func_01ff9218(void *, const char *, ...);
extern u8 *func_020672ec(void);
extern H *func_0205d828(u8 *a, s32 b);
extern void func_020925ec(void);
extern void func_0201f188(void *p);
s32 func_02068ec4(void *self)
{
    s32 x;
    H *h;
    func_01ff9218(self, data_0211c50c, &x);
    h = func_0205d828(func_020672ec() + 0x1b8 + 0x9c00, x);
    if (h != 0) {
        if (h->f0c0 == 0) return 2;
        func_020925ec();
        func_0201f188(h->f0c0);
        h->f0c0 = 0;
    }
    return 2;
}
