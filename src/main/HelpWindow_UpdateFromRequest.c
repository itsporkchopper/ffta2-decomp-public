#include "types.h"

typedef struct {
    u8 p0;
    u8 f1;
    u8 p2[2];
    s32 h;
    s32 w;
} G;

typedef struct {
    u16 f0;
    u16 f2;
    union {
        u16 w;
        struct {
            u8 b0 : 1;
            u8 b1 : 1;
            u8 r : 6;
            u8 hi;
        } b;
    } f4;
} P;

extern G gHelpWindowMessageFlagNineSourceStorage;
extern P gHelpWindowLastRequestStorage;
extern void HelpWindow_RecreateFromRequestTask(void);
extern void Obj_ClearWindowTextById(s32 w);
extern void Msg_CopyRecord(u16 id, void *buf);
extern void GraphicsHeap_SetGlyphUploadLinearBuffer(s32 h, s32 n);
extern void Obj_SetWindowTextById(s32 w, void *buf);
extern void *Mem_AllocSigned(s32 a, s32 b);
extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern void HelpWindow_FormatItemText(void *p, u16 id);
extern s32 Text_GetSizeWithTerminator(void *p);
extern void EventMessage_InitOwnedTextRecord(void *a, s32 b, s32 c, void *d);
extern void Mem_FreeThunk(void *p);
extern void Task_Create(s32 a, void *f, s32 b, s32 c);

void HelpWindow_UpdateFromRequest(P *p)
{
    u8 buf[16];
    void *r5;
    s32 w = gHelpWindowMessageFlagNineSourceStorage.w;
    if (w == -1) {
        return;
    }
    if (p->f4.b.b0 == 0 && p->f4.b.b1 == 0) {
        return;
    }
    if (gHelpWindowMessageFlagNineSourceStorage.f1 == 0) {
        return;
    }
    gHelpWindowMessageFlagNineSourceStorage.f1 = 0;
    if (gHelpWindowLastRequestStorage.f4.b.b0 == 1 && p->f4.b.b0 == 1) {
        Obj_ClearWindowTextById(w);
        Msg_CopyRecord(p->f0, buf);
        GraphicsHeap_SetGlyphUploadLinearBuffer(gHelpWindowMessageFlagNineSourceStorage.h, 0x3200);
        Obj_SetWindowTextById(gHelpWindowMessageFlagNineSourceStorage.w, buf);
        gHelpWindowMessageFlagNineSourceStorage.f1 = 1;
    } else if (gHelpWindowLastRequestStorage.f4.b.b1 == 1 && p->f4.b.b1 == 1) {
        Obj_ClearWindowTextById(w);
        r5 = Mem_AllocSigned(5, 0xc8);
        MI_CpuFill8(r5, 0, 0xc8);
        HelpWindow_FormatItemText(r5, p->f0);
        EventMessage_InitOwnedTextRecord(r5, Text_GetSizeWithTerminator(r5), 0, buf);
        GraphicsHeap_SetGlyphUploadLinearBuffer(gHelpWindowMessageFlagNineSourceStorage.h, 0x3200);
        Obj_SetWindowTextById(gHelpWindowMessageFlagNineSourceStorage.w, buf);
        Mem_FreeThunk(r5);
        gHelpWindowMessageFlagNineSourceStorage.f1 = 1;
    } else {
        Task_Create(5, HelpWindow_RecreateFromRequestTask, 0x1000, 0xaf);
        gHelpWindowMessageFlagNineSourceStorage.f1 = 0;
    }
    gHelpWindowLastRequestStorage = *p;
}
