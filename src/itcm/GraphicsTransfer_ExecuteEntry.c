#include "types.h"
typedef struct {
    u32 argument0;
    u32 argument1;
    u32 byteCount;
    u8 dispatchIndex : 6;
} GraphicsTransferEntryView;
typedef void (*GraphicsTransferOperation)(u32, u32, u32);
extern GraphicsTransferOperation gGraphicsTransferOperations[];
extern void DC_FlushRange(u32 a, u32 b);
void GraphicsTransfer_ExecuteEntry(GraphicsTransferEntryView *entry)
{
    GraphicsTransferOperation operation = gGraphicsTransferOperations[entry->dispatchIndex];
    if (entry->argument0 != 0) {
        DC_FlushRange(entry->argument0, entry->byteCount);
    }
    operation(entry->argument0, entry->argument1, entry->byteCount);
}
