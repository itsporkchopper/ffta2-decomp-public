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
extern u32 FSi_GetOverlayBinarySize(F *);
extern void FS_ClearOverlayImage(F *);
extern s32 FS_ReadFile(B *, u32, u32);
extern void FS_CloseFile(B *);

BOOL FS_LoadOverlayFile(F *f)
{
    B b;
    S s;
    u32 n;

    FS_InitFile(&b);
    s = FS_GetOverlayFileID(f);
    if (!FS_OpenFileFast(&b, s)) {
        return 0;
    }
    n = FSi_GetOverlayBinarySize(f);
    FS_ClearOverlayImage(f);
    if (n != FS_ReadFile(&b, f->f4, n)) {
        FS_CloseFile(&b);
        return 0;
    }
    FS_CloseFile(&b);
    return 1;
}
