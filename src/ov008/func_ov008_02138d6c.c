#include "types.h"

extern void *data_ov008_02139d10;
extern void *func_0201f134(u32 a, u32 b, u32 c, u32 d);
extern void func_02009594(void *p, u32 v, u32 n);

void func_ov008_02138d6c(void)
{
    void *p;
    if (data_ov008_02139d10 != 0) {
        return;
    }
    p = func_0201f134(5, 0x18, 2, 1);
    data_ov008_02139d10 = p;
    func_02009594(p, 0, 0x18);
}
