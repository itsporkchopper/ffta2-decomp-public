#pragma opt_lifetimes off
#include "types.h"
typedef struct { u16 a, b; } Pt;
typedef struct { u8 p0[8]; u32 id; } L;
typedef struct { u32 f0; L *list; } G;
typedef struct {
    u16 a, b, c, d;
    u8 *str;
    u8 w0, w1;
    u8 p0e[2];
    u32 f10, f14, f18;
    u16 f1c;
    u8 p1e[2];
    u32 f20;
    u32 flag : 1;
} A;
extern G gObjManager;
extern u8 gObjTileTextEncodedLineStorage[];
extern u8 *ResourceHeap_Alloc(s32 a, s32 b);
extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern void MI_CpuCopy8(void *s, void *d, s32 n);
extern void Obj_InitBaseState(u8 *o);
extern s32 Text_GetLineWidth(u8 *s, s32 v);
extern s32 Text_IsControlCode(u32 c);
extern s32 Text_ControlCodeEquals(u32 c, s32 w);
extern u32 Text_GetControlCode(u32 c);
extern u32 Text_GetControlArgument(u8 *p);
extern s32 Text_GetLineLength(u8 *s);
extern u8 *Text_ResolveSubstitution(u32 a, s32 b);
extern u32 FX_ModS32(u32 a, u32 b);
extern void Obj_InitializeTileTextTransferLayout(u8 *o, s32 a, s32 b, u8 *c);
extern void Obj_BuildAndUploadTileTextGraphics(u8 *o, s32 a, s32 b, u8 *c, u32 d);
extern void DList_Append(u8 *o, L *l);
u32 Obj_CreateTileText(A *a)
{
    u32 *vals;
    u8 *data;
    u32 r4;
    u8 *o;
    u8 *r6;
    u32 hi;
    u32 n;
    u8 *r9;
    struct { volatile s32 line; u32 vals[62]; } frame;
    o = ResourceHeap_Alloc(4, 0x3a0);
    MI_CpuFill8(o, 0, 0x3a0);
    Obj_InitBaseState(o);
    *(u32 *)(o + 8) = gObjManager.list->id;
    *(u32 *)(o + 0xc) = 3;
    *(Pt *)(o + 0x10) = *(Pt *)&a->a;
    *(Pt *)(o + 0x14) = *(Pt *)&a->c;
    *(u32 *)(o + 0x198) = a->f14;
    MI_CpuFill8(o + 0x274, 0, 0xfc);
    *(u32 *)(o + 0x384) = a->f10;
    *(u32 *)(o + 0x388) = a->f18;
    *(u16 *)(o + 0x372) = a->f1c;
    if (a->flag == 1) {
        *(u16 *)(o + 0x10) = (256 - Text_GetLineWidth(a->str, 0)) / 2;
    }
    hi = 0;
    frame.line = 0;
    r6 = a->str;
    goto cond;
body:
    n = 0;
    MI_CpuFill8(frame.vals, 0, 0xf8);
    MI_CpuFill8(gObjTileTextEncodedLineStorage, 0, 0x3e);
    data = gObjTileTextEncodedLineStorage;
    vals = frame.vals;
    goto icond;
ibody:
    if (Text_IsControlCode(*r6) == 0) goto plain;
    r4 = Text_GetControlArgument(r6);
    switch (Text_GetControlCode(*r6)) {
    default:
        r6 += 2;
        break;
    case 5:
        hi = r4;
        r6 += 2;
        break;
    case 10:
        r9 = Text_ResolveSubstitution(r4, 0);
        if (r9 == 0) {
            r6 += 2;
            break;
        }
        r4 = 0;
        goto fcond;
    fbody:
        data[n] = r9[r4];
        vals[n] = hi | FX_ModS32(*(u32 *)(o + 0x384), 4);
        r6 += 2;
        n = (u8)(n + 1);
        r4++;
    fcond:
        if (r4 < Text_GetLineLength(r9)) goto fbody;
        break;
    case 12:
    case 13:
    case 15:
        data[n] = *r6; r6++;
        vals[n] = hi | FX_ModS32(*(u32 *)(o + 0x384), 4);
        n = (u8)(n + 1);
        goto plain;
    }
    goto icond;
plain:
    data[n] = *r6; r6++;
    vals[n] = hi | FX_ModS32(*(u32 *)(o + 0x384), 4);
    n = (u8)(n + 1);
icond:
    if (Text_ControlCodeEquals(*r6, 0) != 0) goto idone;
    if (Text_ControlCodeEquals(*r6, 1) != 0) goto idone;
    if (*r6 != 0) goto ibody;
idone:
    o[0x274] = n;
    MI_CpuCopy8(frame.vals, o + 0x278, 0xf8);
    if (Text_ControlCodeEquals(*r6, 1) != 0 && *r6 == 0) goto end;
    if (Text_IsControlCode(*r6) != 0) r6++;
    frame.line = (u8)(frame.line + 1);
    r6++;
cond:
    if ((u32)(r6 - a->str) < Text_GetLineLength(a->str) + 1) goto body;
end:
    Obj_InitializeTileTextTransferLayout(o, a->w0, a->w1, gObjTileTextEncodedLineStorage);
    Obj_BuildAndUploadTileTextGraphics(o, a->w0, a->w1, gObjTileTextEncodedLineStorage, a->f20);
    DList_Append(o, gObjManager.list);
    gObjManager.list->id++;
    return *(u32 *)(o + 8);
}
