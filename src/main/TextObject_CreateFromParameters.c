#include "types.h"
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_common_subs off
#pragma opt_loop_invariants off

typedef struct { u16 cnt : 10; u16 mid : 5; u16 flag : 1; } EF;

typedef struct {
    u8 b0;
    u8 pad1;
    u16 cnt : 10;
    u16 mid : 5;
    u16 flag : 1;
} Ent;

typedef struct {
    u32 w0;
    u8 b4;
    u8 b5;
    u8 f6 : 1;
    u8 pad7;
} E8;

typedef struct N {
    u8 pad0[8];
    s16 f8;
    s16 fa;
    s16 fc;
    u8 padE[2];
    s32 f10;
    s32 f14;
    u8 pad18[4];
    s32 f1c;
    u8 f20_0 : 1;
    u8 pad21[3];
    Ent e[0x3e];
    u8 *f11c;
    s32 f120;
    u16 f124;
    u8 f126;
    u8 f127;
    E8 e8[4];
    s32 f148_0 : 3;
    u32 f148_3 : 1;
    u32 f148_4 : 1;
    u32 f148_5 : 1;
    u32 f148_6 : 1;
    u8 pad14c[0x158 - 0x14c];
} N;

typedef struct {
    s16 f0;
    s16 f2;
    s32 f4;
    s32 f8;
    u8 *fc;
    u32 f10[0x3c];
    u8 pad100[8];
    u8 b108[0x40];
    s32 pad148;
    s32 f14c;
    u8 b150;
    u8 pad151;
    u16 h152;
    u32 f154;
    u32 f158;
    u8 b15c_0 : 1;
    u8 b15c_1 : 1;
    u8 b15c_2 : 1;
    u8 b15c_3 : 1;
    u8 b15c_4 : 1;
} A;

typedef struct {
    s32 type;
    u8 mode;
    u8 pad[3];
    void *f8;
    s32 fc;
    s32 pad10[2];
} P;

typedef struct {
    N *head;
    N *head2;
    u8 c8;
    u8 c9;
    s16 sa;
} L;

extern L gTextObjectLists;

extern N *Mem_AllocSigned(s32 heap, s32 size);
extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern s32 Text_GetLineLength(u8 *s);
extern s32 Text_IsControlCode(u32 c);
extern u8 Text_GetControlArgument(u8 *p);
extern s32 Text_GetControlCode(u32 c);
extern u8 *Text_ResolveSubstitution(s32 v, s32 z);
extern s32 EventMessage_GetTokenAdvance(u8 *p, s32 z);
extern E8 *TextObject_AllocInlineGraphicSlot(N *n);
extern s32 Text_GetInlineGraphicWidth(u32 w);
extern s32 Text_AreFirstLinesEqual(u8 *a, u8 *b);
extern void Mem_FreeThunk(u8 *p);
extern s32 Text_GetSizeWithTerminator(u8 *s);
extern void Text_Copy(u8 *d, u8 *s);
extern s32 Text_FormatEncodedValue(u8 *dst, P *p);
extern u8 Text_GetLineWidth(u8 *h, s32 unused);
extern void DList_Append(N *n, L *l);

N *TextObject_CreateFromParameters(A *a)
{
    u32 len2;
    u8 *h;
    u8 buf1[0x3e];
    u8 buf2[0x3e];
    P pp;
    u32 v5;
    u32 len;
    u16 acc = 0;
    u8 cnt = 0;
    N *n;
    s32 t;
    u8 *str;
    u32 k;
    s8 sh = 0;
    E8 *q;
    u32 cap;
    u32 prev;
    s32 m;

    if (a->b15c_3 == 1) {
        n = Mem_AllocSigned(a->f158, 0x158);
    } else {
        n = Mem_AllocSigned(3, 0x158);
    }
    MI_CpuFill8(n, 0, 0x158);
    MI_CpuFill8((u8 *)n + 8, 0, 0x1c);
    n->f14 = -1;
    n->f148_3 = 1;
    n->f20_0 = a->b15c_0;
    n->fa = a->f0;
    n->fc = a->f2;
    n->f10 = a->f4;
    n->f1c = a->f8;
    n->f11c = (u8 *)a->fc;
    n->f148_4 = a->b15c_1;
    n->f148_5 = a->b15c_2;
    n->f148_6 = a->b15c_4;
    if (n->f148_5 == 0) {
        k = 0;
        len = Text_GetLineLength(a->fc);
        goto lc;
lb:
        if (Text_IsControlCode(a->fc[k]) != 0) {
            v5 = Text_GetControlArgument(a->fc + k);
            t = Text_GetControlCode(a->fc[k]);
            switch (t - 10) {
            case 0:
                str = Text_ResolveSubstitution(v5, 0);
                cap = Text_GetLineLength(str);
                if (str != 0) {
                    v5 = 0;
                    goto l10c;
l10b:
                    buf1[cnt] = str[v5];
                    if (cnt == 0) {
                        n->e[cnt].b0 = sh;
                        sh = 0;
                    } else {
                        m = cnt - 1;
                        { u32 tt = EventMessage_GetTokenAdvance(buf1 + m, 0) & 0xff; n->e[cnt].b0 = tt + n->e[m].b0; }
                    }
                    acc = acc + a->b108[k];
                    n->e[cnt].cnt = acc;
                    n->e[cnt].mid = (u16)a->f10[k];
                    v5++;
                    n->e[cnt].flag = 1;
                    cnt = cnt + 1;
l10c:
                    if (v5 < cap) goto l10b;
                }
                break;
            case 1:
                q = TextObject_AllocInlineGraphicSlot(n);
                if (q != 0) {
                    q->w0 = v5;
                    if (cnt == 0) {
                        q->b4 = sh;
                        sh = 0;
                    } else {
                        v5 = cnt - 1;
                        { u32 tt = EventMessage_GetTokenAdvance(buf1 + v5, 0) & 0xff; q->b4 = sh + (n->e[v5].b0 + tt); }
                    }
                    q->b5 = 0;
                    sh = sh + Text_GetInlineGraphicWidth(q->w0);
                }
                break;
            case 2:
                sh = sh - v5;
                break;
            case 3:
                sh = sh + v5;
                break;
            case 5:
                if (v5 == 0) sh = sh + 6;
                break;
            default:
                break;
            }
            k++;
        } else {
            buf1[cnt] = a->fc[k];
            if (cnt != 0) {
                q = (E8 *)(cnt - 1);
                { u32 tt = EventMessage_GetTokenAdvance(buf1 + (s32)q, 0) & 0xff; n->e[cnt].b0 = sh + (n->e[(s32)q].b0 + tt); }
            } else {
                n->e[cnt].b0 = sh;
            }
            {
                u32 off = (u32)cnt * 4;
                EF *base = (EF *)((u8 *)n + 0x26);
                acc = acc + a->b108[k];
                ((EF *)((u8 *)base + off))->cnt = acc;
                ((EF *)((u8 *)base + off))->mid = (u16)a->f10[k];
                ((EF *)((u8 *)base + off))->flag = 1;
                cnt = cnt + 1;
                sh = 0;
            }
        }
        k++;
lc:
        if (k < len) goto lb;
        buf1[cnt] = 0;
        if (Text_AreFirstLinesEqual(buf1, n->f11c) == 0) {
            if (n->f148_4 != 0) {
                Mem_FreeThunk(n->f11c);
            }
            n->f11c = (u8 *)Mem_AllocSigned(3, Text_GetSizeWithTerminator(buf1));
            n->f148_4 = 1;
            Text_Copy(n->f11c, buf1);
        }
    } else {
        MI_CpuFill8(&pp, 0, 0x18);
        pp.type = 2;
        h = n->f11c;
        pp.f8 = &h;
        Text_FormatEncodedValue(buf2, &pp);
        len2 = Text_GetLineLength(buf2);
        n->f11c = (u8 *)Mem_AllocSigned(3, len2 + 1);
        n->f148_4 = 1;
        Text_Copy(n->f11c, buf2);
        k = 0;
        goto ld;
le:
        n->e[k].flag = 1;
        if (k == 0) {
            n->e[k].b0 = 0;
        } else {
            prev = k - 1;
            { s32 tt = EventMessage_GetTokenAdvance(n->f11c + prev, 0); n->e[k].b0 = tt + n->e[prev].b0; }
        }
        k++;
ld:
        if (k < len2) goto le;
    }
    n->f8 = gTextObjectLists.sa;
    n->f120 = a->f14c;
    n->f126 = a->b150;
    n->f124 = a->h152;
    n->f127 = Text_GetLineWidth(n->f11c, 0);
    n->f148_0 = a->f154;
    switch (n->f148_0) {
    case 0:
        break;
    case 1:
        n->fa = n->fa - n->f127 / 2;
        break;
    case 2:
        n->fa = n->fa - n->f127;
        break;
    }
    DList_Append(n, &gTextObjectLists);
    gTextObjectLists.c8++;
    gTextObjectLists.sa++;
    return n;
}
