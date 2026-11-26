#include "types.h"

extern s32 ItemInfo_AreTextTransfersComplete(void);

s32 PartyMenu_AreItemInfoTextTransfersComplete(void) {
    if (ItemInfo_AreTextTransfersComplete() != 0) return 1;
    return 0;
}
