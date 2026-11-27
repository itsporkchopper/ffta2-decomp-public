#include "types.h"
typedef struct { u16 h0; u16 h2; u16 h4; } T6;
typedef struct { u16 h0; s8 s2; s8 s3; u8 f4_0 : 1; u8 f4_1 : 1; } A;
typedef struct {
    s32 f0, f4, f8, fc;
    s16 h10, h12;
    u8 b14, b15;
    u8 pad[2];
    s32 f18, f1c;
    u32 fl;
} S;
extern struct { u8 b0, b1; u8 pad[2]; s32 f4; s32 f8; } gHelpWindowMessageFlagNineSourceStorage;
extern T6 gHelpWindowLastRequestStorage;
extern void Msg_CopyRecord(u32, void *);
extern u8 *Mem_AllocSigned(u32, u32);
extern void MI_CpuFill8(void *, u32, u32);
extern void HelpWindow_FormatItemText(u8 *, u32);
extern u32 Text_GetSizeWithTerminator(u8 *);
extern void EventMessage_InitOwnedTextRecord(u8 *, u32, u32, void *);
extern s32 Scene_GetCurrentId(void);
extern void GraphicsHeap_SetGlyphUploadLinearBuffer(s32, u32);
extern s32 Obj_CreateMessageWindow(void *, void *);
extern void Obj_RequestOpenById(void);
extern void Mem_FreeThunk(void *);

void HelpWindow_CreateFromRequest(A *a)
{
    u8 *p = 0;
    struct { u32 buf[4]; S s; } w;
    if (gHelpWindowMessageFlagNineSourceStorage.f8 != -1) return;
    if (a->f4_0 == 1) {
        Msg_CopyRecord(a->h0, w.buf);
    } else {
        if (a->f4_1 != 1) return;
        p = Mem_AllocSigned(5, 0xc8);
        MI_CpuFill8(p, 0, 0xc8);
        HelpWindow_FormatItemText(p, a->h0);
        EventMessage_InitOwnedTextRecord(p, Text_GetSizeWithTerminator(p), 0, w.buf);
    }
    MI_CpuFill8(&w.s, 0, 0x24);
    w.s.f8 = 1;
    w.s.f4 = 0;
    w.s.fc = 0;
    w.s.f18 = 0;
    w.s.f1c = 1;
    w.s.fl |= 8;
    w.s.h10 = 0x7fff;
    w.s.h12 = 0x7fff;
    w.s.f0 = 0;
    w.s.f8 = 1;
    w.s.h12 = a->s3 + 0x14;
    w.s.b14 = 0xfc;
    if (a->f4_0 == 1) w.s.b15 = 0x38; else w.s.b15 = 0x48;
    w.s.fl = (w.s.fl & ~1) | 3;
    w.s.f18 = 0;
    w.s.fl = (w.s.fl & ~0x200) | ((gHelpWindowMessageFlagNineSourceStorage.b0 & 1) << 9);
    if (Scene_GetCurrentId() != 3) w.s.fl |= 0x1000;
    GraphicsHeap_SetGlyphUploadLinearBuffer(-1, 0);
    if (gHelpWindowMessageFlagNineSourceStorage.f4 != -1) {
        w.s.fl |= 0x800;
        GraphicsHeap_SetGlyphUploadLinearBuffer(gHelpWindowMessageFlagNineSourceStorage.f4, 0x3200);
    }
    gHelpWindowMessageFlagNineSourceStorage.f8 = Obj_CreateMessageWindow(&w.s, w.buf);
    Obj_RequestOpenById();
    if (p != 0) Mem_FreeThunk(p);
    gHelpWindowLastRequestStorage = *(T6 *)a;
}
