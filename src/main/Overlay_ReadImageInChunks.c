#include "types.h"

typedef struct { void *a; u32 b; } S;

typedef struct F {
    u8 pad0[4];
    u32 f4;
} F;

typedef struct B {
    u32 f[18];
} B;

extern void FS_InitFile(B *);
extern S FS_GetOverlayFileID(F *);
extern BOOL FS_OpenFileFast(B *, S);
extern u32 Overlay_GetStoredBinarySize(F *);
extern void FS_ClearOverlayImage(F *);
extern s32 FS_ReadFile(B *, u32, u32);
extern void FS_CloseFile(B *);

BOOL Overlay_ReadImageInChunks(F *f)
{
    B b;
    S s;
    s32 n;
    s32 chunk;
    u32 p;

    FS_InitFile(&b);
    s = FS_GetOverlayFileID(f);
    if (!FS_OpenFileFast(&b, s)) {
        return 0;
    }
    n = Overlay_GetStoredBinarySize(f);
    FS_ClearOverlayImage(f);
    p = f->f4;
    for (;;) {
        if (n > 0x800) {
            chunk = 0x800;
            n -= 0x800;
        } else {
            chunk = n;
            n = 0;
        }
        if (chunk != FS_ReadFile(&b, p, chunk)) {
            FS_CloseFile(&b);
            return 0;
        }
        if (n > 0) {
            p += chunk;
            continue;
        }
        break;
    }
    FS_CloseFile(&b);
    return 1;
}
