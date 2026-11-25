#include "types.h"

typedef struct {
    u8 pad[0x110];
    u8 mat[0x30];
} G;

typedef struct {
    u32 pad[3];
    void (*cb)(int);
} A;

extern G *gTitle;
extern s32 func_020d0f98(u8 a, void *b, u32 c);
extern void func_020d0f7c(s32 a, u8 b);
extern void MTX_Identity43_(void *);
extern void MTX_TransApply43(void *, void *, s32, s32, s32);
extern void MTX_ScaleApply43(void *, void *, s32, s32, s32);
extern s32 Efx_IsHandleSequenceActive(s32 a, u32 b);

s32 Title_StartEffectSequenceAndWait(A *a, u32 b, u32 c, s32 d)
{
    s32 h = func_020d0f98(b, gTitle->mat, 0);
    func_020d0f7c(h, c);
    for (;;) {
        MTX_Identity43_(gTitle->mat);
        MTX_TransApply43(gTitle->mat, gTitle->mat, 0, 0, -100);
        MTX_ScaleApply43(gTitle->mat, gTitle->mat, 0x1000, 0x1000, 0x1000);
        if (Efx_IsHandleSequenceActive(h, c) == 0) break;
        a->cb(1);
        if (d == 0) continue;
        if (--d == 0) break;
    }
    return h;
}
