#include "types.h"

extern s32 func_02021c4c(void);
extern void Efx_DrawInstancesByType(u32);
extern void func_02022c08(void);

void func_02026e58(void)
{
    if (func_02021c4c() != 0) {
        Efx_DrawInstancesByType(2);
    }
    Efx_DrawInstancesByType(1);
    Efx_DrawInstancesByType(3);
    func_02022c08();
}
