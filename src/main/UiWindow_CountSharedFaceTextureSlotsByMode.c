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

#pragma opt_strength_reduction off
u32 UiWindow_CountSharedFaceTextureSlotsByMode(u32 mode)
{
    s32 i;
    u8 n = 0;
    E *e;

    if (gUiWindows.f24 == 0) {
        return 0;
    }
    i = 0;
    goto c;
b:
    e = &gUiWindows.f24->e[i];
    switch (mode) {
    case 0:
        if (e->f0 == 0) {
            n++;
        }
        break;
    case 1:
        if (e->flag != 0) {
            n++;
        }
        break;
    case 2:
        if (e->f0 != 0) {
            if (e->flag == 0) {
                n++;
            }
        }
        break;
    }
    i++;
c:
    if (i < 2) goto b;
    return n;
}
