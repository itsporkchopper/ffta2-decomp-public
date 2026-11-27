#include "types.h"

typedef struct {
    u32 f0;
    u32 f4;
    u8 pad[0x1c - 8];
    void *f1c;
} Q;

typedef struct {
    u8 b0;
    void *f4;
    u32 f8;
    u16 hc;
    u8 be;
    u8 bf;
    Q *f10;
} R;

typedef struct {
    u8 pad[0x170];
    R r;
    Q q;
    u8 pad1a4[0x1a4 - 0x1a4];
    u32 f1a4;
    u16 h1a8;
    u16 h1aa;
} O;

extern u32 gUiWindowSharedTextChoiceAndSequenceStorage[];
extern void UiWindow_CreateAndOpenResourceRequestDisplay();
extern u32 EventAudio_GetPlayer(s32 v);
extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern void UiSequence_SetCommandBuffer(void *o, void *p, s32 n);
extern void UiSequence_AppendCommand(void *o, s32 k, u32 v);
extern void UiObj_SetRect(void *o, u16 a, u16 b, s32 c, u16 d);
extern void UiObj_ShowTree(void *o);

void UiWindow_BuildGameOverSequence(O *o)
{
    Q *q = &o->q;
    R *r;
    u32 t;

    MI_CpuFill8(q, 0, 0x20);
    q->f0 = gUiWindowSharedTextChoiceAndSequenceStorage[0x12];
    q->f4 = gUiWindowSharedTextChoiceAndSequenceStorage[0x13];
    q->f1c = o;
    r = &o->r;
    r->b0 = 0;
    r->f4 = UiWindow_CreateAndOpenResourceRequestDisplay;
    r->f8 = 0;
    r->hc = 0;
    r->be = 0x20;
    r->bf = 0;
    r->f10 = q;
    UiSequence_SetCommandBuffer(o, (u8 *)o + 0xb0, 0x18);
    t = EventAudio_GetPlayer(0);
    o->f1a4 = t;
    o->h1a8 = 0;
    o->h1aa = 0xb4;
    UiSequence_AppendCommand(o, 0xb, (u32)&o->r);
    UiSequence_AppendCommand(o, 0xe, 0x30000);
    UiSequence_AppendCommand(o, 0x15, t);
    UiSequence_AppendCommand(o, 5, 0x21c);
    UiSequence_AppendCommand(o, 0x11, 0);
    UiSequence_AppendCommand(o, 7, 0x5640003);
    UiSequence_AppendCommand(o, 0x12, 0);
    UiSequence_AppendCommand(o, 0x17, (u32)&o->f1a4);
    UiSequence_AppendCommand(o, 5, 0x78);
    UiSequence_AppendCommand(o, 0x18, 0x3c0301);
    UiSequence_AppendCommand(o, 5, 0x3c);
    UiSequence_AppendCommand(o, 0xd, 0);
    UiSequence_AppendCommand(o, 0xa, 0);
    UiObj_SetRect(o, 0, 0, 0x100, 0xc0);
    UiObj_ShowTree(o);
}
