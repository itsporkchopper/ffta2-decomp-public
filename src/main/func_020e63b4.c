#include "types.h"
extern u8 *func_020e33d8();
extern void func_020e391c(u8 *o);
void func_020e63b4(void)
{
    u8 *o = func_020e33d8();
    if (o == 0) {
        return;
    }
    func_020e391c(o);
}
