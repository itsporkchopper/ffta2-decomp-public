#include "types.h"

typedef struct {
    u8 pad[0x21c];
    u8 b21c;
    u8 b21d;
} X;

typedef struct {
    u32 handle;
    u32 f4;
    X *instance;
} EfxCommonHandleEntryView;

extern EfxCommonHandleEntryView *EfxCommon_FindHandleEntry(u32);

void EfxCommon_SetSequenceArguments(u32 handle, u8 b, u8 c)
{
    EfxCommonHandleEntryView *entry = EfxCommon_FindHandleEntry(handle);

    if (entry != 0 && entry->instance != 0) {
        entry->instance->b21c = b;
        entry->instance->b21d = c;
    }
}
