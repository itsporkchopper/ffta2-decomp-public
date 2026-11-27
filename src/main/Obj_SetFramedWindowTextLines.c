#include "types.h"

typedef struct S {
    s16 x, y;
    s32 f4, f8;
    s32 fc;
    u8 pad10[0x148 - 0x10];
    s32 f148;
    void *f14c;
    u8 f150;
    u8 pad151;
    s16 h152;
    u8 pad154[8];
    u8 b0 : 1;
} S;
typedef struct O {
    u8 pad0[0x10];
    s16 x, y;
    u16 w14;
    u8 pad16[0x198 - 0x16];
    s32 f198;
    u8 pad19c[0x1b0 - 0x19c];
    s32 f1b0;
    u8 pad1b4[0x26c - 0x1b4];
    s32 f26c;
    u32 fl0 : 7;
    u32 fl1 : 1;
    u8 pad274[0x300 - 0x274];
    s16 pad300[0x54 / 2];
    s16 ids[10];
    s16 ids2[10];
} O;
typedef struct I {
    u8 n;
    u8 pad1[3];
    s32 a[0x80];
    s32 b[0x80];
    s32 f404;
} I;
extern void Obj_ResetWindowTextState(void *p);
extern void MI_CpuFill8(void *, u32, u32);
extern s32 Text_GetLineWidth(s32 v, s32 z);
extern s16 TextObject_CreateWithGlyphUpload(S *s);
extern void TextObject_SetAllGlyphPaletteOffsetsById(s32 id, s32 v);

#pragma opt_strength_reduction off
#pragma opt_lifetimes off
void Obj_SetFramedWindowTextLines(O *o, I *in)
{
    S s;
    s32 i;
    Obj_ResetWindowTextState((u8 *)o + 0x274);
    o->f198 = in->f404;
    i = 0;
    goto cond1;
body1:
    MI_CpuFill8(&s, 0, 0x160);
    s.f150 = 31;
    s.h152 = 0x7fff;
    s.b0 = 1;
    s.b0 = 0;
    s.f8 = 0;
    s.fc = in->a[i];
    s.f148 = o->f198;
    s.f14c = o;
    if (o->fl1 == 0) {
        s.x = o->x + 8;
    } else {
        s32 r = Text_GetLineWidth(s.fc, 0);
        s32 d = o->w14 - r;
        s.x = o->x + d / 2;
    }
    if (o->f1b0 == 0) {
        s.y = o->y + 4 + i * 16;
    } else {
        s.y = o->y + 13 + i * 16;
    }
    s.f4 = -100;
    o->ids[i] = TextObject_CreateWithGlyphUpload(&s);
    if (in->b[i] != 0) {
        s.fc = in->b[i];
        s.x = o->x + 8;
        o->ids2[i] = TextObject_CreateWithGlyphUpload(&s);
    }
    i++;
cond1:
    if (i < in->n) goto body1;
    i = 0;
    goto cond2;
body2:
    if (o->ids[i] != -1) TextObject_SetAllGlyphPaletteOffsetsById(o->ids[i], o->f26c);
    if (o->ids2[i] != -1) TextObject_SetAllGlyphPaletteOffsetsById(o->ids2[i], o->f26c);
    i++;
cond2:
    if (i < 10) goto body2;
}
