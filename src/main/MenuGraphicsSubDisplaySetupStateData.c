#include "types.h"

typedef struct {
    u16 upperTextMessageId;
    u16 lowerTextMessageId;
    union {
        u8 packedFlags;
        struct {
            u8 setupTaskComplete : 1;
            u8 useMirroredUnitPreviews : 1;
            u8 useBattleOrderUnitStrip : 1;
        } bits;
    } flags;
    u8 resetTail;
} SubDisplaySetupRequestStateView;

SubDisplaySetupRequestStateView gMenuGraphicsSubDisplaySetupStateStorage;
