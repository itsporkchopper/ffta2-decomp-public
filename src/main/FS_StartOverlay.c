#include "types.h"

typedef struct { u8 b[0x14]; } T;

typedef struct O {
    u32 f0;
    u8 *f4;
    u32 f8;
    u32 fc;
    void (**f10)(void);
    void (**f14)(void);
    u8 pad18[4];
    u32 low : 24;
    u32 hi : 8;
} O;

extern T gFsEmptyOverlayDigestRangeAnchor[];
extern u8 gResourceHeap4InitializationPending[];
extern u32 FSi_GetOverlayBinarySize(O *);
extern BOOL FSi_CompareDigest(T *, u8 *, u32);
extern void MI_CpuFill8(u8 *, u32, u32);
extern void OS_Terminate(void);
extern void MIi_UncompressBackward(u8 *);
extern void DC_FlushRange(u8 *, u32);

void FS_StartOverlay(O *o)
{
    u32 n = FSi_GetOverlayBinarySize(o);
    void (**p)(void);
    void (**e)(void);

    if (*(u16 *)0x027ffc40 == 2) {
        BOOL ok = 0;
        if (o->hi & 2) {
            if (o->f0 < (T *)(gResourceHeap4InitializationPending + 4) - gFsEmptyOverlayDigestRangeAnchor) {
                ok = FSi_CompareDigest(&gFsEmptyOverlayDigestRangeAnchor[o->f0], o->f4, n);
            }
        }
        if (!ok) {
            MI_CpuFill8(o->f4, 0, n);
            OS_Terminate();
            return;
        }
    }
    if (o->hi & 1) {
        MIi_UncompressBackward(o->f4 + n);
    }
    DC_FlushRange(o->f4, o->f8);
    p = o->f10;
    e = o->f14;
    for (; p < e; p++) {
        if (*p != 0) {
            (*p)();
        }
    }
}
