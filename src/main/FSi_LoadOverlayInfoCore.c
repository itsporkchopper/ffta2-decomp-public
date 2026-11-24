#include "types.h"
#pragma opt_propagation off

typedef struct { void *a; u32 b; } S;
typedef struct { u8 b[0x20]; } E;

typedef struct F {
    u8 pad0[0x20];
    u32 f20, f24, f28;
} F;

typedef struct B {
    u8 pad0[0x24];
    u32 f24, f28;
    u8 pad2c[0x1c];
} B;

extern void FS_InitFile(B *);
extern BOOL FS_OpenFileDirect(B *, u32, u32, u32, u32);
extern s32 FS_ReadFile(B *, F *, u32);
extern void FS_CloseFile(B *);
extern S FS_GetOverlayFileID(F *);
extern BOOL FS_OpenFileFast(B *, S);

BOOL FSi_LoadOverlayInfoCore(F *f, u32 flag, u32 n, u32 c, u32 e1, u32 e2, u32 e3, u32 e4)
{
    B b;
    S s;
    u32 off;
    E *r6;
    u32 r7;

    if (flag == 0) {
        r7 = e2;
        r6 = (E *)e1;
    } else {
        r7 = e4;
        r6 = (E *)e3;
    }
    off = n << 5;
    if (off >= r7) {
        return 0;
    }
    FS_InitFile(&b);
    if (!FS_OpenFileDirect(&b, c, (u32)r6 + off, (u32)r6 + r7, -1)) {
        return 0;
    }
    if (FS_ReadFile(&b, f, 0x20) != 0x20) {
        FS_CloseFile(&b);
        return 0;
    }
    FS_CloseFile(&b);
    f->f20 = flag;
    s = FS_GetOverlayFileID(f);
    if (!FS_OpenFileFast(&b, s)) {
        return 0;
    }
    f->f24 = b.f24;
    f->f28 = b.f28 - b.f24;
    FS_CloseFile(&b);
    return 1;
}
