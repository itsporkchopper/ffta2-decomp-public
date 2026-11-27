#include "types.h"

typedef struct { u32 f0; u32 f4; u8 b8; u8 pad9; u16 ha; u16 hc; u8 pade[0xe]; void *f1c; } Ar;
typedef struct { u8 b0; void *f4; s32 f8; u16 hc; u8 be; u8 bf; Ar *f10; } E;
typedef struct {
    u8 pad[0xb4];
    u8 pad2[0xc8];
    E e;
    Ar ar;
    s32 f1b0;
    s32 f1b4;
    s32 f1b8;
    u8 b1bc;
    u8 pad3;
    u16 h1be;
} O;
typedef struct { u32 f0; u32 f4; u32 f8; u32 fc; u32 f10; u32 f14; } D;
extern D gUiWindowSharedTextChoiceAndSequenceStorage;
extern void MI_CpuFill8(void *, s32, s32);
extern void UiSequence_SetCommandBuffer(O *, void *, s32);
extern void UiSequence_AppendCommand(O *, s32, s32);
extern void UiObj_SetRect(O *, s32, s32, s32, s32);
extern void UiObj_ShowTree(O *);
extern void UiWindow_CreateAndOpenResourceRequestDisplay(void);

void UiWindow_BuildBattleStartBannerSequence(O *o)
{
    Ar *a = &o->ar;
    E *e;
    MI_CpuFill8(a, 0, 0x20);
    e = &o->e;
    a->f0 = gUiWindowSharedTextChoiceAndSequenceStorage.f10;
    a->f4 = gUiWindowSharedTextChoiceAndSequenceStorage.f14;
    a->b8 = 1;
    a->ha = 0xfffe;
    a->hc = 9;
    a->f1c = o;
    o->e.b0 = 0;
    e->f4 = UiWindow_CreateAndOpenResourceRequestDisplay;
    e->f8 = 0;
    e->hc = 0;
    e->be = 0x20;
    e->bf = 0;
    e->f10 = a;
    o->f1b0 = 0;
    o->f1b4 = 0x3f000000;
    o->f1b8 = 0x3f800000;
    o->b1bc = 0;
    o->h1be = 0xfffe;
    UiSequence_SetCommandBuffer(o, (u8 *)o + 0xbc, 0x18);
    UiSequence_AppendCommand(o, 0xb, (s32)&o->e);
    UiSequence_AppendCommand(o, 0xe, 0x30000);
    UiSequence_AppendCommand(o, 5, 0);
    UiSequence_AppendCommand(o, 0x16, 0x2000f);
    UiSequence_AppendCommand(o, 0x13, (s32)&o->f1b0);
    UiSequence_AppendCommand(o, 5, 0x1e);
    UiSequence_AppendCommand(o, 6, 3);
    UiSequence_AppendCommand(o, 0x14, 0);
    UiSequence_AppendCommand(o, 0xd, 0);
    UiSequence_AppendCommand(o, 0xf, (s32)&o->b1bc);
    UiSequence_AppendCommand(o, 0x10, 0);
    UiObj_SetRect(o, 0, 0, 0x100, 0xc0);
    UiObj_ShowTree(o);
}
