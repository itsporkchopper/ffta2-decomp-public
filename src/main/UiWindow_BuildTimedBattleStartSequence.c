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
} O;

extern u32 gUiWindowSharedTextChoiceAndSequenceStorage[];
extern void UiWindow_CreateAndOpenResourceRequestDisplay();
extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern void UiSequence_SetCommandBuffer(void *o, void *p, s32 n);
extern void UiSequence_AppendCommand(void *o, s32 k, u32 v);
extern void UiObj_SetRect(void *o, u16 a, u16 b, s32 c, u16 d);
extern void UiObj_ShowTree(void *o);

void UiWindow_BuildTimedBattleStartSequence(O *o)
{
    Q *q = &o->q;
    R *r;

    MI_CpuFill8(q, 0, 0x20);
    q->f0 = gUiWindowSharedTextChoiceAndSequenceStorage[8];
    q->f4 = gUiWindowSharedTextChoiceAndSequenceStorage[9];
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
    UiSequence_AppendCommand(o, 0xb, (u32)&o->r);
    UiSequence_AppendCommand(o, 0xe, 0x30000);
    UiSequence_AppendCommand(o, 5, 0x60);
    UiSequence_AppendCommand(o, 0x16, 0x20014);
    UiSequence_AppendCommand(o, 5, 0x72);
    UiSequence_AppendCommand(o, 0x16, 0x20015);
    UiSequence_AppendCommand(o, 5, 0x1e);
    UiSequence_AppendCommand(o, 0xd, 0);
    UiObj_SetRect(o, 0, 0, 0x100, 0xc0);
    UiObj_ShowTree(o);
}
