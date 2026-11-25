#include "types.h"

typedef struct {
    u8 pad0[0x1c];
    u32 f1c_0 : 1;
    u32 f1c_1 : 1;
} E;

typedef struct {
    u32 f0;
    E *e;
    u8 pad8[0xc];
    u16 h14;
    u16 h16;
    s32 f18;
    s32 f1c;
    s32 f20;
    u16 h24;
    u8 b26;
    u8 b27;
} O;

extern void Msg_GetString(u32 a, s32 *b, s32 *c);
extern void Heap_FreeById(s32 a, s32 *b);
extern u32 Text_CountExpandedUnits(s32 a);
extern s32 Heap_AllocById(s32 a, u32 b);
extern s32 UiText_TestUploadMark(O *o);
extern void *UiText_GetBufferAddress(O *o);
extern void Text_BuildGlyphUpload(void *a, s32 b, s32 c, s32 d);
extern void UiText_MarkUpload(O *o);

void UiText_SetMessage(O *o, u32 a)
{
    if (a == 0xffff) {
        o->f20 = 0;
        o->f1c = 0;
        return;
    }
    Msg_GetString(a, &o->f20, &o->f1c);
    if (o->e->f1c_1 == 0) {
        if ((o->b27 & 1) == 0) {
            if (o->f18 != -1) {
                Heap_FreeById(1, &o->f18);
                o->f18 = -1;
            }
            o->f18 = Heap_AllocById(1, Text_CountExpandedUnits(o->f20) << 6);
        }
        o->h14 = 0;
    }
    if (UiText_TestUploadMark(o) != 0) {
        return;
    }
    Text_BuildGlyphUpload(UiText_GetBufferAddress(o), o->f20, o->f1c, 0);
    UiText_MarkUpload(o);
}
