#include "types.h"
extern u32 EventScript_GetSceneResourceEntryId(void);
extern void func_02098dec(u32 a, u32 b);
s32 func_0209e260(u8 *self, u8 *p) {
    func_02098dec(EventScript_GetSceneResourceEntryId(), p[2]);
    return 0x10;
}
