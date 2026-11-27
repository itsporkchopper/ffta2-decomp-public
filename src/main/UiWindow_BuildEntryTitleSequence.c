#include "types.h"

typedef struct { u32 f0; u32 f4; u8 b8; u8 pad9; u16 ha; u16 hc; u8 pade[0xe]; void *f1c; } Ar;
typedef struct { u8 b0; void *f4; s32 f8; u16 hc; u8 be; u8 bf; Ar *f10; } E;
typedef struct {
    u8 pad[0xb4];
    s32 fb4;
    u8 pad2[0xc0];
    E e;
    Ar ar;
} O;
typedef struct { u32 f0; u32 f4; u32 f8; u32 fc; } D;
extern D gUiWindowSharedTextChoiceAndSequenceStorage;
extern void MI_CpuFill8(void *, s32, s32);
extern void UiSequence_SetCommandBuffer(O *, void *, s32);
extern void UiSequence_AppendCommand(O *, s32, void *);
extern void UiObj_SetRect(O *, s32, s32, s32, s32);
extern void UiObj_ShowTree(O *);
extern void UiWindow_CreateAndOpenResourceRequestDisplay(void);

void UiWindow_BuildEntryTitleSequence(O *o)
{
    Ar *a = &o->ar;
    E *e;
    MI_CpuFill8(a, 0, 0x20);
    a->f0 = gUiWindowSharedTextChoiceAndSequenceStorage.f8;
    a->f4 = gUiWindowSharedTextChoiceAndSequenceStorage.fc;
    a->b8 = 1;
    a->ha = o->fb4 + 0x1770;
    a->hc = 0x1b;
    a->f1c = o;
    o->e.b0 = 0;
    e = &o->e;
    e->f4 = UiWindow_CreateAndOpenResourceRequestDisplay;
    e->f8 = 0;
    e->hc = 0;
    e->be = 0x20;
    e->bf = 0;
    e->f10 = a;
    UiSequence_SetCommandBuffer(o, (u8 *)o + 0xb8, 0x18);
    UiSequence_AppendCommand(o, 0xb, &o->e);
    UiSequence_AppendCommand(o, 0xd, 0);
    UiSequence_AppendCommand(o, 0xa, 0);
    UiObj_SetRect(o, 0, 0, 0x100, 0xc0);
    UiObj_ShowTree(o);
}
