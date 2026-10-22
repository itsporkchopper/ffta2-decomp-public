#include "types.h"

typedef struct { u32 a; u32 b; u32 c; u32 d; } G;
extern G data_ov015_02133680;
extern u8 data_ov015_02133640[], data_ov015_0213364c[];
extern u32 func_020a41dc(s32 a, void *b, s32 c, s32 d);

void func_ov015_02132fc0(void)
{
    data_ov015_02133680.b = func_020a41dc(0, data_ov015_02133640, 1, 0);
    data_ov015_02133680.c = func_020a41dc(0, data_ov015_0213364c, 1, 0);
}
