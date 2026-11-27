#include "types.h"

typedef struct {
    u8 pad[0xdc];
} TitleSaveDirectoryAccess;

extern s32 SaveMenu_ReadDirectoryBlocks(void *a, void *b, void *c);
extern s32 SaveMenu_GetLatestDirectoryIndex(void *a);
extern s32 SaveMenu_ValidateDirectoryBlock(void *a, u32 b);
extern s32 SaveMenu_FindSlotPayloadIndex(void *a, u32 b);

u32 Title_CheckSaveDirectoryAvailability(void *scene, void *ioState)
{
    TitleSaveDirectoryAccess directoryCopies[2];
    TitleSaveDirectoryAccess *directory;
    s32 x, y;
    u32 unavailable;

    if (SaveMenu_ReadDirectoryBlocks(scene, directoryCopies, ioState) == 1) {
        return 1;
    }
    directory = &directoryCopies[SaveMenu_GetLatestDirectoryIndex(directoryCopies)];
    if (SaveMenu_ValidateDirectoryBlock(directory, 0) == 0) {
        return 1;
    }
    x = SaveMenu_FindSlotPayloadIndex(directory, 0);
    y = SaveMenu_FindSlotPayloadIndex(directory, 1);
    unavailable = 1;
    if (x >= 0) {
        unavailable = 0;
    }
    if (y >= 0) {
        unavailable = 0;
    }
    return unavailable;
}
