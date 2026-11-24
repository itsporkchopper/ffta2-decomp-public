#include "types.h"

extern s32 ItemInfo_AreTextTransfersComplete(void);

s32 func_ov011_02141574(void) {
    if (ItemInfo_AreTextTransfersComplete() != 0) return 1;
    return 0;
}
