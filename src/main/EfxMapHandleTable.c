#include "types.h"

typedef struct {
    u32 handle;
    u32 resourceId;
    u32 resourceGroup;
    u32 instance;
    u32 loadRequest;
    u32 resourceFileSize;
    s8 state;
    u8 pad[3];
} EfxMapHandleEntry;

typedef char EfxMapHandleEntrySize[(sizeof(EfxMapHandleEntry) == 0x1c) ? 1 : -1];

EfxMapHandleEntry gEfxMapHandleEntries[8];
