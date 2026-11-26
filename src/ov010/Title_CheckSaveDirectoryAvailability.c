#include "types.h"

typedef struct {
    u8 pad[0xdc];
} TitleSaveDirectoryAccess;

extern s32 func_0210d52c(void *a, void *b, void *c);
extern s32 func_0210d550(void *a);
extern s32 func_0210d59c(void *a, u32 b);
extern s32 func_0210d674(void *a, u32 b);

u32 Title_CheckSaveDirectoryAvailability(void *scene, void *ioState)
{
    TitleSaveDirectoryAccess directoryCopies[2];
    TitleSaveDirectoryAccess *directory;
    s32 x, y;
    u32 unavailable;

    if (func_0210d52c(scene, directoryCopies, ioState) == 1) {
        return 1;
    }
    directory = &directoryCopies[func_0210d550(directoryCopies)];
    if (func_0210d59c(directory, 0) == 0) {
        return 1;
    }
    x = func_0210d674(directory, 0);
    y = func_0210d674(directory, 1);
    unavailable = 1;
    if (x >= 0) {
        unavailable = 0;
    }
    if (y >= 0) {
        unavailable = 0;
    }
    return unavailable;
}
