#include "types.h"
typedef struct { u8 a, b, c, d, e, f, g, h; } E;
extern E data_021318ac[];
extern E data_021318ad[];
extern E data_021318ae[];
extern E data_021318af[];
extern E data_021318b0[];
extern E data_021318b1[];
extern E data_021318b2[];
extern E data_021318b3[];
extern s32 func_020e8b6c(void);
void func_ov004_02136bf0(void)
{
    s32 i = 0;
    goto cond;
body:
    data_021318b0[i].a = data_021318ac[i].a;
    data_021318b1[i].a = data_021318ad[i].a;
    data_021318b2[i].a = data_021318ae[i].a;
    data_021318b3[i].a = data_021318af[i].a;
    i++;
cond:
    if (i < func_020e8b6c()) goto body;
}
