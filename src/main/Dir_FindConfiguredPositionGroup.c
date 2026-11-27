#include "types.h"
extern u8 gDirFirstPositionGroupPrimaryX[][16];
extern u8 gDirFirstPositionGroupPrimaryY[][16];
extern u8 gDirFirstPositionGroupFirstAlternateX[][16];
extern u8 gDirConfiguredPositionGroupRecordTailStorage[][16];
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
    if (c == gDirFirstPositionGroupPrimaryX[i][0] && p[1] == gDirFirstPositionGroupPrimaryY[i][0]) return i;
    k = 0;
    goto condk;
bodyk:
    if (gDirFirstPositionGroupFirstAlternateX[i][k * 2] == 0xff) goto nexti;
    if (c == gDirFirstPositionGroupFirstAlternateX[i][k * 2] && p[1] == gDirConfiguredPositionGroupRecordTailStorage[i][k * 2]) return i;
    k++;
condk:
    if (k < 6) goto bodyk;
nexti:
    i++;
condi:
    if (i < 7) goto bodyi;
    return -1;
}
