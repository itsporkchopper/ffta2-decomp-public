#pragma opt_common_subs off
#include "types.h"
typedef struct { s16 a; s16 b; u32 c; u32 d; u32 e; u8 pad[0x140]; u8 f150; u8 p1; s16 f152; u8 p2[8]; u8 g : 1; u8 h : 1; u8 p3[3]; } W;
typedef struct { u8 p0[0xa]; s16 a; s16 b; u8 p1[2]; u32 c; u8 p2[8]; u32 d; u8 f20 : 1; } S;
extern u8 *Obj_FindById(s32 id);
extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern void TextObject_DestroyThunk(void *p);
extern void *TextObject_CreateFromParametersThunk(W *w);
extern void Obj_RefreshListGlyphUploads(u8 *o);
void Obj_ReplaceListRowTextById(s32 id, u32 idx, u32 e, s32 flag)
{
    u8 *o;
    W w;
    S *s;
    o = Obj_FindById(id);
    MI_CpuFill8(&w, 0, 0x160);
    w.g = 1;
    w.f150 = 0x1f;
    w.f152 = 0x7fff;
    if (idx >= o[0x68c]) idx = 0;
    if (flag) {
        s = *(S **)(o + idx * 4 + 0x474);
        w.a = s->a;
        w.b = s->b;
        w.c = s->c;
        w.d = s->d;
        w.e = e;
        w.g = s->f20;
        w.h = 0;
        TextObject_DestroyThunk(*(void **)(o + idx * 4 + 0x474));
        *(void **)(o + idx * 4 + 0x474) = TextObject_CreateFromParametersThunk(&w);
    } else {
        s = *(S **)(o + idx * 4 + 0x274);
        w.a = s->a;
        w.b = s->b;
        w.c = s->c;
        w.e = e;
        w.h = 0;
        TextObject_DestroyThunk(*(void **)(o + idx * 4 + 0x274));
        *(void **)(o + idx * 4 + 0x274) = TextObject_CreateFromParametersThunk(&w);
    }
    Obj_RefreshListGlyphUploads(o);
}
