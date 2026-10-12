#include "types.h"
extern u8 data_021318ac[][8];
extern u8 data_021318ad[][8];
extern u8 data_021318ae[][8];
extern u8 data_021318af[][8];
extern u8 data_021318b0[][8];
extern u8 data_021318b1[][8];
extern u8 data_021318b2[][8];
extern u8 data_021318b3[][8];
extern s32 func_020e8b6c(void);
void func_ov004_02136bf0(void)
{
    s32 i = 0;
    goto cond;
body:
    { u8 t = data_021318ac[i][0]; data_021318b0[i][0] = t; }
    { u8 t = data_021318ad[i][0]; data_021318b1[i][0] = t; }
    { u8 t = data_021318ae[i][0]; data_021318b2[i][0] = t; }
    { u8 t = data_021318af[i][0]; data_021318b3[i][0] = t; }
    i++;
cond:
    if (i < func_020e8b6c()) goto body;
}
