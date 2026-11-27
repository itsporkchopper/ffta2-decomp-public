#include "types.h"
extern void func_02098e10(void);
extern void Scene_RequestCommonResources(void);
s32 func_0209f368(u8 *self, u8 *cmd) {
    func_02098e10();
    Scene_RequestCommonResources();
    return 0x21;
}
