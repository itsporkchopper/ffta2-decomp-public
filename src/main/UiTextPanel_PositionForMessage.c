#include "types.h"

typedef struct Ent {
    u8 pad0[0x7c];
    s16 f7c;
    s16 f7e;
    s16 f80;
    s16 f82;
    s16 f84;
    s16 f86;
} Ent;

typedef struct Gl {
    u8 pad[0x14];
    u8 *f14;
} Gl;

typedef struct Rec {
    u8 pad0[4];
    s16 f4;
    s16 f6;
    u16 f8;
    u16 fa;
} Rec;

typedef struct A6 {
    u16 h[6];
} A6;

typedef struct Dim {
    s16 pad0[4];
    s16 f8;
} Dim;

typedef struct P {
    Dim *f0;
    u8 pad4[8];
    s16 fc;
    u8 padE[2];
    u16 f10;
    u8 pad12[0xe];
    void *f20;
} P;

typedef struct Obj {
    u8 pad0[0x1c];
    s16 f1c;
    s16 f1e;
    u8 pad20[0x5c];
    u8 f7c;
    u8 pad7d[4];
    u8 f81;
    u16 f82;
    u16 f84;
    s8 f86;
    u8 pad87;
    s32 pad88 : 19;
    s32 f88_19 : 1;
} Obj;

extern Gl gUiWindows;
extern void *gUiWindowSharedHelpLayoutResource;
extern const u16 gUiWindowUnitFaceTextVariantOneTransitionTail[];

extern Rec *UiResource_FindLayoutById(void *g, u32 n);
extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern s32 Msg_GetString(s32 a, s32 b, s32 c);
extern void Text_Copy(void *p, s32 a);
extern void Text_ConcatFirstSegments(void *p, void *q, s32 a);
extern s32 Text_GetLineWidth(void *p, s32 a);

void UiTextPanel_PositionForMessage(Obj *o, u8 a1, P *p)
{
    Rec *rec;
    s32 j;
    s32 d;
    s32 m;
    u8 buf[0x3e];
    A6 arr;
    s32 w;
    s32 t;

    rec = UiResource_FindLayoutById(gUiWindowSharedHelpLayoutResource, o->f84);
    if (o == 0) return;
    if (o->f88_19 == 0) {
        t = rec->f4;
        o->f1c = t;
        o->f1c = t + *(s16 *)(gUiWindows.f14 + o->f86 * 4 + 0x7c);
        o->f1e = rec->f6 - rec->fa * a1;
        o->f1e = o->f1e + *(s16 *)(gUiWindows.f14 + o->f86 * 4 + 0x7e);
    } else {
        t = rec->f4;
        o->f1c = t;
        o->f1c = t + ((Ent *)gUiWindows.f14)->f84;
        t = rec->f6;
        o->f1e = t;
        o->f1e = t + ((Ent *)gUiWindows.f14)->f86;
    }
    if (o->f88_19 == 0 && p->f20 != 0) {
        m = 0;
        if (o->f82 == 0x4274) {
            arr = *(A6 *)(gUiWindowUnitFaceTextVariantOneTransitionTail + 0x16);
            j = 0;
            goto cond;
        body:
            {
                MI_CpuFill8(buf, 0, 0x3e);
                Text_Copy(buf, Msg_GetString(0x4274, 0, 0));
                Text_ConcatFirstSegments(buf, buf, Msg_GetString(arr.h[j], 0, 0));
                w = Text_GetLineWidth(buf, 0);
                if (m < w) m = w;
                j++;
            }
        cond:
            if (j < 6) goto body;
        } else {
            m = Text_GetLineWidth(p->f20, m);
        }
        if (m < 0x54) m = 0x54;
        d = p->f10 - 0xc - m;
        if (d < 0) d = 0;
        if (o->f86 == 0) {
            o->f1c = o->f1c + d;
        } else {
            o->f1c = o->f1c - d;
            { s32 q = rec->f4; q = p->f0->f8 - q; p->fc = d + (q < 0 ? -q : q); }
        }
    }
    o->f81 = a1;
}
