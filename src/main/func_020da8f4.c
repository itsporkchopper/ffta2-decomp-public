#include "types.h"

extern void func_02093b84(s32);
extern void func_020912e4(void);
extern void Scene_SetSubmode(s32);
extern void func_02113fc0(void);

void func_020da8f4(void)
{
    func_02093b84(1);
    func_020912e4();
    Scene_SetSubmode(0);
    func_02113fc0();
}
