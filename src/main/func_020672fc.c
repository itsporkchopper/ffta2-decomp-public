#include "types.h"
typedef struct { u8 pad[0xc918]; u32 f918; } G;
extern G *func_020672ec(void);
extern s32 func_020620c4(u32 a);
extern s32 func_020ac54c(void);
extern void func_02047790(void *p);
typedef struct { u8 pad[0xc]; void (*cb)(s32); } C;
void func_020672fc(C *c)
{
    if (func_020672ec()->f918 == 0)
        return;
    if (func_020620c4(func_020672ec()->f918) == 0) {
        func_020672ec()->f918 = 0;
        return;
    }
w:
    if (func_020ac54c() == 0) {
        c->cb(1);
        goto w;
    }
    func_02047790(c);
}
