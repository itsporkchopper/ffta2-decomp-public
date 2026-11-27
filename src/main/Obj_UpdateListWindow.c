#include "types.h"

typedef struct T {
    u8 pad0[0xc];
    s16 y;
    u8 pad0e[0x20 - 0x0e];
    u8 b0 : 1;
    u8 pad21[0x124 - 0x21];
    u16 c124;
} T;
typedef struct O {
    u8 pad0[0x10];
    s16 x;
    s16 y;
    u16 w14;
    u8 b16;
    u8 pad17[0x194 - 0x17];
    s16 h194;
    u8 pad196[0x1a0 - 0x196];
    s32 f1a0;
    s32 f1a4;
    s32 f1a8;
    u8 pad1ac[4];
    s32 f1b0;
    u8 pad1b4[0x270 - 0x1b4];
    u32 pad_b : 1;
    u32 b1 : 1;
    u8 pad274[0x274 - 0x274];
    T *a274[128];
    T *a474[128];
    u8 pad674[0x67c - 0x674 - 0];
    s32 f67c;
    s32 f680;
    s32 f684;
    u8 pad688[4];
    u8 b68c;
    u8 pad68d;
    u8 b68e;
    u8 pad68f[0x694 - 0x68f];
    s16 h694;
    u8 pad696[0x79c - 0x696];
    u8 b79c[256];
} O;
typedef struct { u8 pad[0x274]; T *row[256]; } Rows274;
typedef struct { u8 pad[0x474]; T *row[256]; } Rows474;
extern void Obj_SetListWindowTextVisible(O *o, s32 v);
extern void Obj_SetChoiceIndicatorsVisible(O *o, s32 v);
extern void Obj_InitListHitRects(O *o);
extern void TextObject_TranslateArray(void *p, s32 a, s32 b, s32 c);
extern void TextObject_TranslateIdArray(void *p, s32 a, s32 b, s32 c);
extern void Obj_SnapListWindowToTargetX(O *o, s32 v);
extern void Obj_SetUpdateEnabled(O *o, s32 v);
extern void Obj_SetDrawEnabled(O *o, s32 v);
extern void Obj_ProcessListInput(O *o);
extern void TextObject_SetAllGlyphPaletteOffsetsById(s32 a, s32 b);
extern void TextObject_SetVisibleById(s32 a, s32 b);
extern void TextObject_SetAllGlyphPaletteOffsets(T *t, s32 v);

#pragma opt_lifetimes off
#pragma opt_common_subs off
s32 Obj_UpdateListWindow(O *o)
{
    s32 v = 0;
    s32 a, b;
    s32 four;
    T *t;
    s32 sel;
    u32 i;
    s32 ty;
    u32 col;
    s32 oy;
    s32 mode;
    if (o->b1 == 0) return 0;
    if (o->f67c == 2) v = 6;
    switch (o->f1a0) {
    case 0:
        Obj_SetListWindowTextVisible(o, 0);
        Obj_SetChoiceIndicatorsVisible(o, 0);
        break;
    case 1:
        o->f1a4 = 1;
        o->h194 -= 1;
        if (o->h194 > 0) break;
        switch (o->f680) {
        case 0:
            Obj_SetChoiceIndicatorsVisible(o, 1);
            Obj_InitListHitRects(o);
            break;
        case 1:
            Obj_SetChoiceIndicatorsVisible(o, 1);
            if (o->x <= o->h694) break;
            o->x -= 16;
            TextObject_TranslateArray((u8 *)o + 0x274, o->b68c, -16, 0);
            TextObject_TranslateArray((u8 *)o + 0x474, o->b68c, -16, 0);
            TextObject_TranslateIdArray((u8 *)o + 0x674, 1, -16, 0);
            if (o->x > o->h694) break;
            Obj_SnapListWindowToTargetX(o, v);
            Obj_InitListHitRects(o);
            break;
        case 2:
            Obj_SetChoiceIndicatorsVisible(o, 1);
            if (o->x >= o->h694) break;
            o->x += 16;
            TextObject_TranslateArray((u8 *)o + 0x274, o->b68c, 16, 0);
            TextObject_TranslateArray((u8 *)o + 0x474, o->b68c, 16, 0);
            TextObject_TranslateIdArray((u8 *)o + 0x674, 1, 16, 0);
            if (o->x < o->h694) break;
            Obj_SnapListWindowToTargetX(o, v);
            Obj_InitListHitRects(o);
            break;
        case 3:
            Obj_SetListWindowTextVisible(o, 0);
            Obj_SetChoiceIndicatorsVisible(o, 0);
            if (o->f1a8 >= 0x1000) break;
            o->f1a8 += 0x300;
            if (o->f1a8 < 0x1000) break;
            o->f1a8 = 0x1000;
            Obj_SetChoiceIndicatorsVisible(o, 1);
            Obj_InitListHitRects(o);
            break;
        }
        break;
    case 4:
        Obj_ProcessListInput(o);
        break;
    case 3:
        four = 4;
        o->f1a4 = four;
        o->h194 -= 1;
        if (o->h194 > 0) break;
        switch (o->f680) {
        case 0:
            Obj_SetListWindowTextVisible(o, 0);
            Obj_SetChoiceIndicatorsVisible(o, 0);
            Obj_SetUpdateEnabled(o, 0);
            Obj_SetDrawEnabled(o, 0);
            o->f1a4 = 5;
            break;
        case 1:
            if (o->x >= 0x100) break;
            o->x += 16;
            TextObject_TranslateArray((u8 *)o + 0x274, o->b68c, 16, 0);
            TextObject_TranslateArray((u8 *)o + 0x474, o->b68c, 16, 0);
            TextObject_TranslateIdArray((u8 *)o + 0x674, 1, 16, 0);
            if (o->x < 0x100) break;
            o->x = 0x100;
            Obj_SetUpdateEnabled(o, 0);
            Obj_SetDrawEnabled(o, 0);
            o->f1a4 = 5;
            break;
        case 2:
            if (o->x <= -o->w14) break;
            o->x -= 16;
            TextObject_TranslateArray((u8 *)o + 0x274, o->b68c, four - 0x14, 0);
            TextObject_TranslateArray((u8 *)o + 0x474, o->b68c, -16, 0);
            TextObject_TranslateIdArray((u8 *)o + 0x674, 1, -16, 0);
            a = o->w14;
            if (o->x > -a) break;
            o->x = -a;
            Obj_SetUpdateEnabled(o, 0);
            Obj_SetDrawEnabled(o, 0);
            o->f1a4 = 5;
            break;
        case 3:
            Obj_SetListWindowTextVisible(o, 0);
            Obj_SetChoiceIndicatorsVisible(o, 0);
            if (o->f1a8 <= 0xd6) break;
            o->f1a8 -= 0x300;
            if (o->f1a8 > 0xd6) break;
            o->f1a8 = 0;
            Obj_SetUpdateEnabled(o, 0);
            Obj_SetDrawEnabled(o, 0);
            o->f1a4 = 5;
            break;
        }
        break;
    }
    TextObject_SetAllGlyphPaletteOffsetsById(*(s16 *)((u8 *)o + 0x674), 12);
    i = 0;
    goto c1;
b1:
    {
        if (o->b79c[i] & 1) {
            col = 0x4210;
            sel = 0;
        } else {
            col = 0x7fff;
            sel = (i == o->b68e) ? 9 : 0;
        }
        ((Rows274 *)o)->row[i]->c124 = col;
        TextObject_SetAllGlyphPaletteOffsets(((Rows274 *)o)->row[i], sel);
        if (((Rows474 *)o)->row[i] != 0) {
            ((Rows474 *)o)->row[i]->c124 = col;
            TextObject_SetAllGlyphPaletteOffsets(((Rows474 *)o)->row[i], sel);
        }
    }
    i++;
c1:
    if (i < o->b68c) goto b1;
    TextObject_SetVisibleById(*(s16 *)((u8 *)o + 0x674), 1);
    mode = o->f680;
    if (mode == 3 && o->f1a0 != 1 && o->f1a0 != 3 && o->f1a4 != 5) goto go;
    if (mode == 3 || o->f1a0 == 3) goto out;
go:
    if (o->f1b0 != 0) {
        if (o->f684 == 0) { a = 0xe; b = 6; } else { a = 0xd; b = 4; }
    } else if (o->f67c == 2) {
        a = 0x11; b = 6;
    } else if (o->f684 == 0) {
        a = 2; b = 6;
    } else {
        a = 4; b = a;
    }
    i = 0;
    goto c2;
b2:
    {
        t = ((Rows274 *)o)->row[i];
        oy = o->y;
        ty = t->y;
        if (ty >= oy + a && ty + 0x10 <= oy + o->b16 - b) {
            t->b0 = 1;
            if (((Rows474 *)o)->row[i] != 0) ((Rows474 *)o)->row[i]->b0 = 1;
        } else {
            t->b0 = 0;
            if (((Rows474 *)o)->row[i] != 0) ((Rows474 *)o)->row[i]->b0 = 0;
        }
    }
    i++;
c2:
    if (i < o->b68c) goto b2;
out:
    return 0;
}
