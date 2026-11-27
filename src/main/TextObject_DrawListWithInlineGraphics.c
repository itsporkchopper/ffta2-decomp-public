#include "types.h"

typedef struct {
    u32 w0;
    u8 a4;
    u8 a5;
    u8 f6 : 1;
    u8 pad7;
} E;

typedef struct {
    u32 pad0 : 1;
    u32 b1 : 1;
    u32 b2 : 1;
    u32 b3 : 1;
} Q0;

typedef struct {
    u8 pad0[0x270];
    u32 b0 : 1;
    u32 b1 : 1;
    u32 b2 : 1;
    u32 b3 : 1;
} Q;

typedef struct N {
    u8 pad0[4];
    struct N *next;
    s16 f8;
    s16 fa;
    s16 fc;
    s16 fe;
    s32 f10;
    u8 pad14[0x1c - 0x14];
    s32 f1c;
    u8 f20_0 : 1;
    u8 pad21[0x120 - 0x21];
    Q *q;
    u16 f124;
    u8 f126;
    u8 pad127;
    E e[4];
} N;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fc;
    u8 f10;
    u8 pad11;
    u16 f12;
} S;

extern N *gTextObjectLists;
extern u32 data_04000440;
extern void TextObject_DrawGlyphQuads(N *n, s32 v);
extern void UiInlineGraphic_DrawQuad(S *s);

#pragma opt_lifetimes off
#pragma opt_strength_reduction off
void TextObject_DrawListWithInlineGraphics(void)
{
    S s;
    E *e;
    E *ep;
    s32 i;
    s32 v;
    N *n;
    s32 z;
    z = 0;
    *(vu32 *)0x04000440 = 1;
    n = gTextObjectLists;
    goto c1;
b1:
    v = 1;
    if (n->q != 0) {
        if (n->q->b1 == 0 || n->q->b3 != 0) {
            v = z;
        }
    }
    TextObject_DrawGlyphQuads(n, v);
    n = n->next;
c1:
    if (n != 0) goto b1;
    n = gTextObjectLists;
    goto c2;
b2:
    if (n->f126 > 1) {
        if (n->f20_0 == 1 && n->f1c == 0) {
            s.f10 = n->f126;
            s.fc = n->f10;
            s.f12 = n->f124;
            i = 0;
            goto c3;
b3:
            e = n->e;
            ep = &e[i];
            if (ep->f6 != 0) {
                s.f0 = ep->w0;
                s.f4 = n->fa + ep->a4;
                s.f8 = n->fc + ep->a5;
                UiInlineGraphic_DrawQuad(&s);
            }
            i++;
c3:
            if (i < 4) goto b3;
        }
    }
    n = n->next;
c2:
    if (n != 0) goto b2;
}
