#pragma opt_lifetimes off
#include "types.h"

typedef struct {
    u16 h0;
    u8 pad2[2];
    u8 b4;
    u8 pad5[0xd];
    u8 b12;
    u8 pad13[0x11];
    u8 b24 : 1;
} Ent;

typedef struct {
    u8 pad0[8];
    u32 f8;
    u8 padc[0xc];
    u32 textStorage;
    u8 pad1c[0xb];
    u8 b27;
} Obj;

extern Ent *ItemData_GetRecord(u32 a);
extern u32 Msg_GetString(u32 a, u32 b, u32 *c);
extern void UiText_SetString(Obj *o, u32 h, u32 sz);
extern s32 Text_CountExpandedUnits(u32 h);
extern u32 Text_GetNextSegment(u32 h);
extern void Text_Copy(u8 *d, u32 s);
extern void Text_Concat(u8 *d, u8 *s, u32 t);
extern BOOL ItemData_IsWeapon(u32 id);

void ItemMenu_FormatItemHelp(u32 textStorage, u32 textElements, u32 itemId, u8 *annotationBuffer)
{
    u32 h;
    s32 ok;
    Ent *itemRecord = 0;
    s32 i;
    u32 annotationText;
    Obj *b;
    Obj *a;
    u32 sz = 0;
    Obj *c;
    Obj *d;
    Obj *p;
    h = textElements;
    if (itemId != 0 && itemId < 0x19c) ok = 1; else ok = 0;
    if (ok != 0) itemRecord = ItemData_GetRecord(itemId);
    i = 0;
    goto initial_loop_test;
initial_loop_body:
    { Obj *t = ((Obj **)h)[i]; i++; t->b27 = 1; }
initial_loop_test:
    if (i < 4) goto initial_loop_body;
    a = ((Obj **)h)[0];
    b = ((Obj **)h)[1];
    c = ((Obj **)h)[2];
    d = ((Obj **)h)[3];
    p = a;
    if (itemId != 0 && itemRecord != 0 && itemRecord->b12 != 0) {
        p = b;
        b = d;
        d = a;
    }
    h = Msg_GetString((u16)(itemId + 0x9858), 0, &sz);
    p->textStorage = textStorage;
    UiText_SetString(p, h, sz);
    p->f8 |= 0x400000;
    if (h != 0) textStorage += (u32)Text_CountExpandedUnits(h) << 6;
    if (h != 0) h = Text_GetNextSegment(h);
    b->textStorage = textStorage;
    UiText_SetString(b, h, 0);
    b->f8 |= 0x400000;
    if (h != 0) textStorage += (u32)Text_CountExpandedUnits(h) << 6;
    if (h != 0) h = Text_GetNextSegment(h);
    d->textStorage = textStorage;
    UiText_SetString(d, h, 0);
    d->f8 |= 0x400000;
    if (itemId != 0 && itemRecord != 0) {
        annotationText = Msg_GetString((u16)(itemRecord->h0 + 0x4662), 0, &sz);
        Text_Copy(annotationBuffer, annotationText);
        if (ItemData_IsWeapon(itemId) != 0) {
            if (itemRecord->b24 == 1) {
                annotationText = Msg_GetString(0x4661, 0, &sz);
                Text_Concat(annotationBuffer, annotationBuffer, annotationText);
            } else {
                annotationText = Msg_GetString(0x4660, 0, &sz);
                Text_Concat(annotationBuffer, annotationBuffer, annotationText);
            }
        }
        if (itemRecord->b4 != 0) {
            annotationText = Msg_GetString(0x465f, 0, &sz);
            Text_Concat(annotationBuffer, annotationBuffer, annotationText);
            annotationText = Msg_GetString((u16)(itemRecord->b4 + 0x46bc), 0, &sz);
            Text_Concat(annotationBuffer, annotationBuffer, annotationText);
        }
        if (itemRecord->b12 != 0) {
            h = Msg_GetString((u16)(itemRecord->b12 + 0x46c4), 0, &sz);
            UiText_SetString(d, h, sz);
        }
        if (h != 0) textStorage += (u32)Text_CountExpandedUnits(h) << 6;
        c->textStorage = textStorage;
        UiText_SetString(c, annotationBuffer, sz);
    } else {
        if (itemId >= 0x19c && itemId < 0x1af) ok = 1; else ok = 0;
        if (ok != 0) {
            if (h != 0) textStorage += (u32)Text_CountExpandedUnits(h) << 6;
            c->textStorage = textStorage;
            UiText_SetString(c, Msg_GetString(0x4686, 0, &sz), sz);
        } else {
            UiText_SetString(c, 0, 0);
        }
    }
    c->f8 |= 0x400000;
}
