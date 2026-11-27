#include "types.h"

typedef struct I { u8 pad0[2]; u16 h2; s32 w4; s32 w8; u8 b : 1; } I;
typedef struct O {
    u8 pad0[0x198];
    s32 f198;
    u8 pad19c[0x26c - 0x19c];
    s32 f26c;
    u8 pad270[4];
    void *f274;
    u8 pad278[0x28c - 0x278];
    s32 f28c;
    s32 f290;
    u8 pad294[0x338 - 0x294];
    void *f338, *f33c, *f340, *f344, *f348, *f34c;
    u32 fl0 : 1;
    u32 fl1 : 1;
    u32 fl2 : 1;
    u32 fl3 : 1;
    u32 fl4 : 1;
    u8 pad354[0x38c - 0x354];
    u32 pad_b : 1;
    u32 g1 : 1;
} O;
typedef struct A { O *o; I *in; s32 w8; u32 c0 : 1; u32 c1 : 1; u32 c2 : 1; } A;
extern void Obj_ResetWindowTextState(void *p);
extern void Obj_BuildWindowTextPage(O *o, void *sub, s32 a, s32 b, s32 c, s32 d);
extern void TextObject_SetAllGlyphPaletteOffsetsById(s32 id, s32 v);
extern void Obj_DestroyFramedWindowTextObjects(void);
extern void Obj_BuildNextFramedWindowTextPage(void);
extern void Obj_IsFramedWindowTextRevealComplete(void);
extern void Obj_SetFramedWindowTextVisible(void);
extern void Obj_IsFramedWindowGlyphRevealComplete(void);
extern void Obj_FastForwardFramedWindowText(void);

typedef struct L { u8 pad0[0x300]; s16 pad300[0x54 / 2]; s16 ids[10]; s16 ids2[10]; } L;

void Obj_SetFramedWindowText(A *a)
{
    O *o = a->o;
    I *in = a->in;
    s32 i;
    Obj_ResetWindowTextState(&o->f274);
    o->f28c = 0;
    o->f274 = o;
    o->f198 = in->w8;
    o->fl0 = in->b;
    o->f338 = Obj_DestroyFramedWindowTextObjects;
    o->f33c = Obj_BuildNextFramedWindowTextPage;
    o->f340 = Obj_IsFramedWindowTextRevealComplete;
    o->f344 = Obj_SetFramedWindowTextVisible;
    o->f348 = Obj_IsFramedWindowGlyphRevealComplete;
    o->f34c = Obj_FastForwardFramedWindowText;
    o->f290 = a->w8;
    o->fl1 = a->c0;
    o->fl2 = a->c1;
    o->fl4 = a->c2;
    Obj_BuildWindowTextPage(o, &o->f274, in->w4, in->h2, 1, o->g1);
    i = 0;
    goto cond;
body:
    if (((L *)o)->ids[i] != -1) TextObject_SetAllGlyphPaletteOffsetsById(((L *)o)->ids[i], o->f26c);
    if (((L *)o)->ids2[i] != -1) TextObject_SetAllGlyphPaletteOffsetsById(((L *)o)->ids2[i], o->f26c);
    i++;
cond:
    if (i < 10) goto body;
}
