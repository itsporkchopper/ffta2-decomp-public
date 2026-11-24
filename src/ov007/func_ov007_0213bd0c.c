#include "types.h"

extern void *UiElement_FindById(void *, int);
extern void func_020afb64(void *, int);

void func_ov007_0213bd0c(u8 *a)
{
    if (a == 0) {
        return;
    }
    *(u32 *)(a + 0x2ec) |= 0x40;
    func_020afb64(UiElement_FindById(a + 0x24, 0), 0);
    func_020afb64(UiElement_FindById(a + 0x24, 10), 0);
    func_020afb64(UiElement_FindById(a + 0x24, 0x14), 0);
    func_020afb64(UiElement_FindById(a + 0x24, 0x17), 0);
    func_020afb64(UiElement_FindById(a + 0x24, 0x41), 0);
    func_020afb64(UiElement_FindById(a + 0x24, 0x6d), 0);
}
