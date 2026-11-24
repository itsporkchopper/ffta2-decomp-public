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
s32 Auction_HaveBidderSlotValuesChanged(void)
{
    s32 i = 0;
    goto cond;
body:
    if (data_021318b0[i][0] != data_021318ac[i][0]) return 1;
    if (data_021318b1[i][0] != data_021318ad[i][0]) return 1;
    if (data_021318b2[i][0] != data_021318ae[i][0]) return 1;
    if (data_021318b3[i][0] != data_021318af[i][0]) return 1;
    i++;
cond:
    if (i < func_020e8b6c()) goto body;
    return 0;
}
