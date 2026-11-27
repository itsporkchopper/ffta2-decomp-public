#include "types.h"

typedef struct {
    u32 f0;
    u8 b4;
    u8 pad5[3];
    u32 flag : 1;
    u32 rest : 31;
} E;

typedef struct {
    u8 pad[0x7c];
    E e[2];
} S;

typedef struct {
    u8 pad[0x24];
    S *f24;
} G;

extern G gUiWindows;

extern u32 UiTexture_FindFaceForUnit(u32 id);
extern u32 Unit_GetFaceTextureId(u32 id);
extern u32 UiTexture_RequestFaceById(u32 a, s32 b);

#pragma opt_strength_reduction off
#pragma opt_loop_invariants off
#pragma opt_lifetimes off
u32 UiWindow_AcquireUnitFaceTexture(u32 id, u32 *out)
{
    u32 h;
    s32 i;
    E *e;

    if (out != 0) {
        *out = 1;
    }
    if (gUiWindows.f24 == 0) {
        return 0;
    }
    h = UiTexture_FindFaceForUnit(id);
    if (h != 0) {
        i = 0;
        goto c1;
    b1:
        e = &gUiWindows.f24->e[i];
        if (h == e->f0) {
            e->b4++;
            return h;
        }
        i++;
    c1:
        if (i < 2) goto b1;
    }
    i = 0;
    goto c2;
b2:
    e = &gUiWindows.f24->e[i];
    if (e->f0 == 0) goto d2;
    i++;
c2:
    if (i < 2) goto b2;
d2:
    if (i == 2) {
        return 0;
    }
    e->f0 = UiTexture_RequestFaceById(Unit_GetFaceTextureId(id), 1);
    e->b4 = 0;
    e->flag = 0;
    if (e->f0 == 0) {
        if (out != 0) {
            *out = 0;
        }
    } else {
        e->b4 = 1;
        e->flag = 1;
    }
    return e->f0;
}
