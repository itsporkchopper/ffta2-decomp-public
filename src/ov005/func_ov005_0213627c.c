#include "types.h"

typedef struct S { u8 pad[0x34]; void *p; } S;
typedef struct C { u8 pad[0xc]; void (*cb)(s32); } C;
extern S *data_ov005_02138dc0;
extern void func_0201eb08(void);
extern u32 func_0201ead8(void);
extern s32 func_02053574(void *);
extern u32 func_020ca450(void);
extern s32 func_020ca3f8(u8 *, u8 *);
extern s32 func_020ca90c(s32, u8, u8);
extern void func_020ca4ac(void);
extern void func_02053150(void *);
extern void func_0204ff50(void);

void func_ov005_0213627c(C *c)
{
    u8 x, y;
    u32 r;
    func_0201eb08();
    for (;;) {
        if (func_02053574(data_ov005_02138dc0->p) == 8) {
            func_0201eb08();
            return;
        }
        r = func_0201ead8();
        if (func_020ca450() & 2) {
            if (func_020ca3f8(&x, &y) != 0) {
                if (func_020ca90c(0, x, y) == 0) {
                    func_020ca4ac();
                    r = 1;
                }
            }
        }
        if (r & 1) {
            func_02053150(data_ov005_02138dc0->p);
            func_0204ff50();
        }
        c->cb(1);
    }
}
