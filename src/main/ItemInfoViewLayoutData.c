#include "types.h"

typedef struct {
    s16 layoutPrefix[0x62 / 2];
    s16 itemDetailLayoutPrefix[6];
    s16 detailAbilityTextYsAndIconX[4];
    s16 detailAbilityIconAndProgressLayout[8];
    s16 detailAbilityIconAndProgressLayoutCopyTail;
    s16 abilityPageTextPositions[7];
    s16 abilityPageTextPositionsCopyTail;
    s16 groupIconAndItemTextPositions[5];
    s16 itemLearningTextYsAndProgressX[4];
    s16 itemProgressYsAndAbilityIconX[4];
    s16 itemAbilityIconYPositions[3];
} ItemInfoViewLayoutStorage;

// linker-alias: gItemInfoItemDetailLayoutPrefix gItemInfoViewLayoutPrefix 0x62 .bss
// linker-alias: gItemInfoDetailAbilityTextYsAndIconX gItemInfoViewLayoutPrefix 0x6e .bss
// linker-alias: gItemInfoDetailAbilityIconAndProgressLayout gItemInfoViewLayoutPrefix 0x76 .bss
// linker-alias: gItemInfoDetailAbilityIconAndProgressLayoutCopyTail gItemInfoViewLayoutPrefix 0x86 .bss
// linker-alias: gItemInfoAbilityPageTextPositions gItemInfoViewLayoutPrefix 0x88 .bss
// linker-alias: gItemInfoAbilityPageTextPositionsCopyTail gItemInfoViewLayoutPrefix 0x96 .bss
// linker-alias: gItemInfoGroupIconAndItemTextPositions gItemInfoViewLayoutPrefix 0x98 .bss
// linker-alias: gItemInfoItemLearningTextYsAndProgressX gItemInfoViewLayoutPrefix 0xa2 .bss
// linker-alias: gItemInfoItemProgressYsAndAbilityIconX gItemInfoViewLayoutPrefix 0xaa .bss
// linker-alias: gItemInfoItemAbilityIconYPositions gItemInfoViewLayoutPrefix 0xb2 .bss
ItemInfoViewLayoutStorage gItemInfoViewLayoutPrefix;
