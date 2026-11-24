#include "types.h"
extern u8 *Battle_GetContext(void);
extern void func_0205e0f8(void *p, s32 a);
extern void UnitActorManager_RebuildPaletteEffects(void *p);
extern void func_02059d30(void *p);
extern void func_0205e128(void *p, s32 a);
void func_0206f0bc(s32 a)
{
    func_0205e0f8(Battle_GetContext() + 0x9db8, a == 0);
    if (a != 0) {
        UnitActorManager_RebuildPaletteEffects(Battle_GetContext() + 0x9db8);
    } else {
        func_02059d30(Battle_GetContext() + 0x9db8);
    }
    func_0205e128(Battle_GetContext() + 0x9db8, a);
}
