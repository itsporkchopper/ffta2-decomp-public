#include "types.h"
#pragma opt_propagation off

typedef struct { u32 a; u16 b; } S;

extern s32 func_ov013_02135a60(void);
extern S data_ov013_0213e580;
extern u32 data_ov013_0213e560;
extern u32 data_ov013_0213e564;
extern u16 data_ov013_0213e57a;
extern u32 data_ov013_0213e574;
extern u16 data_ov013_0213e578;

s32 func_ov013_021359d4(void)
{
    s32 dummy_;
    data_ov013_0213e580.b = 0;
    data_ov013_0213e580.a = 0;
    data_ov013_0213e560 = 0;
    data_ov013_0213e564 = 0;
    data_ov013_0213e578 = 1;
    data_ov013_0213e57a = 0;
    data_ov013_0213e574 = 0;
    { s32 fl; fl = func_ov013_02135a60() == 0 ? 0 : (fl = 0, 1); return fl; }
}
