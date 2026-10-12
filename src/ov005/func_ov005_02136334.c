#include "types.h"

typedef struct C { u8 pad[0xc]; void (*cb)(s32); } C;
extern void func_0201eb08(void);
extern u32 func_0201ead8(void);
extern u32 func_020ca450(void);
extern s32 func_020ca3f8(u8 *, u8 *);
extern s32 func_020ca90c(s32, u8, u8);
extern void func_020ca4ac(void);

void func_ov005_02136334(C *c)
{
    u8 x, y;
    u32 r;
    func_0201eb08();
    func_020ca4ac();
    for (;;) {
        r = func_0201ead8();
        if (func_020ca450() & 2) {
            if (func_020ca3f8(&x, &y) != 0) {
                if (func_020ca90c(0, x, y) == 0) {
                    func_020ca4ac();
                    r = 1;
                }
            }
        }
        if (r & 3) return;
        c->cb(1);
    }
}
