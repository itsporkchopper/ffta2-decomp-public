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
extern S func_0200c878(F *);
extern BOOL func_0200c3b8(B *, S);
extern u32 func_0200c820(F *);
extern void func_0200c83c(F *);
extern s32 func_0200c56c(B *, u32, u32);
extern void FS_CloseFile(B *);

BOOL FS_LoadOverlayFile(F *f)
{
    B b;
    S s;
    u32 n;

    FS_InitFile(&b);
    s = func_0200c878(f);
    if (!func_0200c3b8(&b, s)) {
        return 0;
    }
    n = func_0200c820(f);
    func_0200c83c(f);
    if (n != func_0200c56c(&b, f->f4, n)) {
        FS_CloseFile(&b);
        return 0;
    }
    FS_CloseFile(&b);
    return 1;
}
