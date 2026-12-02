#include "types.h"

typedef struct EfxResourceGroup EfxResourceGroup;
typedef struct EfxInstance EfxInstance;

typedef struct {
    EfxResourceGroup *resourceGroups[4];
    EfxInstance *instances[4];
    u32 zeroedWordPair[2];
    u16 fullUpdateTypeMask;
    u16 firstDrawTypeMask;
    u16 secondDrawTypeMask;
    u16 h2e;
    u16 h30;
    u16 pad32;
    u32 w34;
    u32 w38;
    u8 b3c;
    u8 b3d;
    u8 b3e;
    u8 pad3f[0x12];
    u16 h52;
    u16 h54;
    u8 pad56[2];
} EfxInstanceResourceState;

// linker-alias: gEfxInstancesByType gEfxResourceGroupsByType 0x10 .bss
// linker-alias: gEfxInitStateZeroedWordPair gEfxResourceGroupsByType 0x20 .bss
// linker-alias: gEfxFullUpdateTypeMask gEfxResourceGroupsByType 0x28 .bss
// linker-alias: gEfxDrawTypeMasks gEfxResourceGroupsByType 0x2a .bss
// linker-alias: gEfxInitStateDefaultFields gEfxResourceGroupsByType 0x2e .bss
EfxInstanceResourceState gEfxResourceGroupsByType;
