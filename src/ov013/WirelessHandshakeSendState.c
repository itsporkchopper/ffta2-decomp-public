#include "types.h"

typedef struct {
    s32 updatePending;
    u8 reserved04[4];
    u16 sessionCounterStamp;
    u8 reserved0a[2];
    u8 stage;
} WirelessHandshakeSendState;

typedef char WirelessHandshakeSendStateSizeCheck[(sizeof(WirelessHandshakeSendState) == 0x10) ? 1 : -1];

// linker-alias: gWirelessHandshakeSendUpdatePendingUnreferencedStorage gWirelessHandshakeSendUpdatePending 4 .bss
// linker-alias: gWirelessHandshakeSendSessionCounterStamp gWirelessHandshakeSendUpdatePending 8 .bss
// linker-alias: gWirelessHandshakeSendSessionCounterStampUnreferencedStorage gWirelessHandshakeSendUpdatePending 10 .bss
// linker-alias: gWirelessHandshakeSendStage gWirelessHandshakeSendUpdatePending 12 .bss
// linker-alias: gWirelessHandshakeSendStageUnreferencedStorage gWirelessHandshakeSendUpdatePending 13 .bss
WirelessHandshakeSendState gWirelessHandshakeSendUpdatePending;
