#include "types.h"
extern void func_01ff9218(void *, const void *, ...);
extern u32 *func_020bca88(void);
extern u32 func_020b5424(u32, u32);
extern const u8 data_0211c4f4[];
s32 func_02068bb0(u8 *self)
{
    u32 sc, s8;
    u32 s4;
    u32 *tab = func_020bca88();
    s32 i;
    func_01ff9218(self, data_0211c4f4, &s4, &sc, &s8);
    *(u32 *)(self + 0x208) = 0;
    i = 0;
    goto cond;
body:
    {
        if (tab[i] != 0 && tab[i] != s4) {
            if (sc == func_020b5424(tab[i], 0x2e)) {
                if (s8 == func_020b5424(tab[i], 0x2f)) {
                    *(u32 *)(self + 0x208) = tab[i];
                    goto end;
                }
            }
        }
    }
    i++;
cond:
    if (i < 0x12) goto body;
end:
    return 2;
}
