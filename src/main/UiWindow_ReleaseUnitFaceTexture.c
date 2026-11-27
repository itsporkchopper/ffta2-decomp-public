#include "types.h"

typedef struct {
    u32 f0;
    u8 b4;
    u8 pad5[3];
    s32 flag : 1;
    s32 rest : 31;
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
extern void UiWindow_ReleaseUnusedFaceTexture(E *e);

#pragma opt_strength_reduction off
void UiWindow_ReleaseUnitFaceTexture(u32 id)
{
    s32 i;
    E *e;

    if (gUiWindows.f24 == 0) {
        return;
    }
    i = 0;
    goto c;
b:
    e = &gUiWindows.f24->e[i];
    if (id == e->f0) goto d;
    i++;
c:
    if (i < 2) goto b;
d:
    e->b4 = e->b4 - 1;
    UiWindow_ReleaseUnusedFaceTexture(e);
}
