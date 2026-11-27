#include "types.h"
extern s32 func_02091608(void);
extern void func_02091738(u32 a);
extern void Efx_StartCurrentResourceSequence(u32 a);
s32 EventScript_OpStartCurrentEfxSequence(u8 *self, u8 *p) {
    if (func_02091608() == 0) return 0x10;
    func_02091738(0);
    Efx_StartCurrentResourceSequence(p[2]);
    return 0x10;
}
