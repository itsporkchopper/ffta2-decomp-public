#include "types.h"

typedef struct { u8 p[9]; u8 f : 3; } T;
extern T *func_ov013_02133330(s32 i);
extern void func_ov013_02132fdc(s32 a);

void func_ov013_021333c4(void)
{
    if (func_ov013_02133330(0)->f == 1) {
        func_ov013_02132fdc(6);
    }
}
