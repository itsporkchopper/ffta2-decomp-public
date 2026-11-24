#include "types.h"
typedef struct { u8 p0[0x37]; u8 f37; } G;
extern G data_0212eed0;
extern s32 SaveData_GetFlag(s32);
void func_02091c14(void)
{
    data_0212eed0.f37 = 0;
    if (SaveData_GetFlag(0x61a) != 0) {
        data_0212eed0.f37 = 2;
        return;
    }
    if (SaveData_GetFlag(0x61b) != 0) {
        data_0212eed0.f37 = 1;
    }
}
