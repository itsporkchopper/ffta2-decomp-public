#include "types.h"

typedef struct S S;
struct S {
    u8 pad[0x7c];
    u8 mode;
    u8 pad1[3];
    s32 f0 : 1;
    s32 f1 : 1;
    s32 f2 : 1;
    s32 f3 : 1;
    u8 b84;
    u8 pad3[0x70c - 0x85];
    S *c[7];
    u32 pad4;
    s32 g0 : 1;
    s32 g1 : 1;
    s32 g2 : 1;
    s32 g3 : 1;
};

extern void UiTextPanel_HideById(u32 v);

void MenuWidget_RequestGridObjectTreeClose(S *s)
{
    s32 i;
    if (s == 0) return;
    if (s->f2) return;
    if (s->f3) return;
    switch (s->mode) {
    case 10:
        s->b84 = 0;
        s->g1 = 0;
        s->g2 = 0;
        s->g3 = 0;
        UiTextPanel_HideById(0x71);
        i = 0;
        goto cond;
body:
        if (s->c[i] != 0) MenuWidget_RequestGridObjectTreeClose(s->c[i]);
        i++;
cond:
        if (i < 7) goto body;
        break;
    case 11:
    case 12:
    case 13:
    case 14:
        break;
    }
    s->f0 = 0;
    s->f1 = 1;
    s->f2 = 1;
}
