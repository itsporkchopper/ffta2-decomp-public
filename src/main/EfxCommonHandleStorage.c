#include "types.h"

typedef struct {
    s32 handle;
    s32 copiedWordAfterHandle;
    s32 instanceAddress;
    s32 copiedWordAfterInstance;
} EfxCommonHandleEntryStorage;

// linker-alias: gEfxCommonFirstHandleEntryCopiedSecondWord gEfxCommonFirstHandleKey 0x4 .bss
// linker-alias: gEfxCommonFirstInstanceAndFollowingEntriesStorage gEfxCommonFirstHandleKey 0x8 .bss
// linker-alias: gEfxCommonLastHandleEntryStorage gEfxCommonFirstHandleKey 0x1f0 .bss
// linker-alias: gEfxCommonHandleGenerationCounter gEfxCommonFirstHandleKey 0x200 .bss
struct {
    EfxCommonHandleEntryStorage entries[32];
    s32 handleGenerationCounter;
} gEfxCommonFirstHandleKey;
