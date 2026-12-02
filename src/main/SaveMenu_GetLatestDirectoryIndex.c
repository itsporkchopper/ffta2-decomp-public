#include "types.h"

typedef struct {
    u8 pad0[4];
    u32 firstBlockCounter;
    u8 pad1[0xe0 - 8];
    u32 secondBlockCounter;
} O;

s32 SaveMenu_GetLatestDirectoryIndex(O *directoryBlocks)
{
    return directoryBlocks->firstBlockCounter <= directoryBlocks->secondBlockCounter;
}
