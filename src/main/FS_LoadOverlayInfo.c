#include "types.h"
#pragma opt_propagation off

typedef struct { void *a; u32 b; } S;

typedef struct F {
    u8 pad0[0x20];
    u32 f20, f24, f28;
} F;

typedef struct B {
    u8 pad0[0x24];
    u32 f24, f28;
    u8 pad2c[0x1c];
} B;

typedef struct G {
    u8 *f0;
    u32 f4;
} G;

extern G gFsArm9OverlayTableRegion;
extern G gFsArm7OverlayTableRegion;
extern u8 gFsRomArchive[];
extern void MI_CpuCopy8(u8 *, F *, u32);
extern void FS_InitFile(B *);
extern void FS_CloseFile(B *);
extern S FS_GetOverlayFileID(F *);
extern BOOL FS_OpenFileFast(B *, S);
extern BOOL FSi_LoadOverlayInfoCore(F *, u32, u32, u8 *, u32, u32, u32, u32);

BOOL FS_LoadOverlayInfo(F *f, u32 flag, u32 n)
{
    B b;
    S s;
    G *g;
    u8 *base;
    u32 off;

    if (flag == 0) {
        g = &gFsArm9OverlayTableRegion;
    } else {
        g = &gFsArm7OverlayTableRegion;
    }
    base = g->f0;
    if (base != 0) {
        off = n << 5;
        if (off >= g->f4) {
            return 0;
        }
        MI_CpuCopy8(base + off, f, 0x20);
        f->f20 = flag;
        FS_InitFile(&b);
        s = FS_GetOverlayFileID(f);
        if (!FS_OpenFileFast(&b, s)) {
            return 0;
        }
        f->f24 = b.f24;
        f->f28 = b.f28 - b.f24;
        FS_CloseFile(&b);
        return 1;
    } else {
        u32 *p = (u32 *)0x027ffe50;
        return FSi_LoadOverlayInfoCore(f, flag, n, gFsRomArchive, p[0], p[1], p[2], p[3]);
    }
}
