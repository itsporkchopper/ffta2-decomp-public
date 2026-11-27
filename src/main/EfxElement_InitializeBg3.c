#include "types.h"

typedef struct T { u8 pad[0x10]; u32 w; u32 h; u16 kind; } T;
typedef struct S { u8 pad[0x10]; u8 *p; u8 pad2[0x1f8]; u32 f20c; u32 f210; } S;
extern s32 EfxElement_InitializeCommonState(void);
extern void EfxElement_EvaluateBg3Curves(void *p);
extern void EfxElement_QueueBg3ResourceUploads(void *p);

s32 EfxElement_InitializeBg3(S *s)
{
    u8 *q;
    T *t;
    vu16 *bg = (vu16 *)0x0400000e;
    if (EfxElement_InitializeCommonState() == 0) return 0;
    q = s->p;
    s->f20c = 0;
    s->f210 = 0;
    EfxElement_EvaluateBg3Curves(s);
    t = *(T **)(q + 0x154);
    if (t == 0) return 0;
    if (t->kind == 8) {
        if (t->w == 0x80 && t->h == 0x80) {
            *bg = (*bg & 0x43) | 0x80;
        } else if (t->w == 0x100 && t->h == 0x100) {
            *bg = (*bg & 0x43) | 0x80 | 0x4000;
        }
    } else {
        *bg = (*bg & 0x43) | 0x84;
    }
    EfxElement_QueueBg3ResourceUploads(*(void **)(q + 0x154));
    *(vu32 *)0x04000000 = (*(vu32 *)0x04000000 & ~0x1f00) | 0x1b00;
    return 1;
}
