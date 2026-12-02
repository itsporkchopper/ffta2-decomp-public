#include "wireless_session.h"

typedef struct {
    WirelessSessionState state;
    s8 messageToggleCounter;
    s8 messageToggle;
    s32 phaseSnapshot;
    s32 lastSystemState;
} WirelessSessionStateStorage;

typedef char WirelessSessionStateStorageSizeCheck[(sizeof(WirelessSessionStateStorage) == 0x2c) ? 1 : -1];

// linker-alias: gWirelessMessageToggleCounter gWirelessSession 0x20 .bss
// linker-alias: gWirelessMessageToggleStorage gWirelessSession 0x21 .bss
// linker-alias: gWirelessPhaseSnapshot gWirelessSession 0x24 .bss
// linker-alias: gWirelessLastSysState gWirelessSession 0x28 .bss
WirelessSessionStateStorage gWirelessSession;
