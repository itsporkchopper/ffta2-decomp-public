#include "types.h"

extern s32 func_02021c4c(void);
extern void func_02027338(u32);
extern void func_02022c08(void);

void func_02026e58(void)
{
    if (func_02021c4c() != 0) {
        func_02027338(2);
    }
    func_02027338(1);
    func_02027338(3);
    func_02022c08();
}
