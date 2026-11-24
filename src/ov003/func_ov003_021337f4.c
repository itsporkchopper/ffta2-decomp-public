#include "types.h"

extern void SaveData_SetFlag(u16);

void func_ov003_021337f4(s32 a) {
    SaveData_SetFlag(a + 0x4e0);
}
