#include "types.h"
extern u8 data_02119bd6[][16];
extern u8 data_02119bd7[][16];
extern u8 data_02119bd8[][16];
extern u8 data_02119bd9[][16];
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_propagation off
#pragma opt_common_subs off
s32 Dir_FindConfiguredPositionGroup(u8 *p) {
    u32 k;
    u32 i = 0;
    u8 c;
    goto condi;
bodyi:
    c = p[0];
    if (c == data_02119bd6[i][0] && p[1] == data_02119bd7[i][0]) return i;
    k = 0;
    goto condk;
bodyk:
    if (data_02119bd8[i][k * 2] == 0xff) goto nexti;
    if (c == data_02119bd8[i][k * 2] && p[1] == data_02119bd9[i][k * 2]) return i;
    k++;
condk:
    if (k < 6) goto bodyk;
nexti:
    i++;
condi:
    if (i < 7) goto bodyi;
    return -1;
}
