#include "types.h"

typedef struct {
    u8 b0;
    void *f4;
    u32 f8;
    u16 hc;
    u8 be;
    u8 bf;
    void *f10;
} R;

typedef struct {
    u8 padx[0xb0];
    void *fb0;
    u32 fb4;
    u8 padb8[0x17c - 0xb8];
    R r;
    u8 pad190[0x1a0 - 0x190];
    u32 f1a0;
    u16 h1a4;
    u16 h1a6;
} O;

extern const u8 gUiWindowBattleClearPayloadKeyStorage[];
extern void UiWindow_CreateBattleClearSequenceChild(void *o);

extern u32 ResourceLoad_GetFilePayloadByKey(void *a, const void *b);
extern void UiSequence_SetCommandBuffer(void *o, void *p, s32 n);
extern void UiSequence_AppendCommand(void *o, s32 k, u32 v);
extern u32 ResourceLoad_GetPayloadByIndex(void *a, s32 b);
extern void UiObj_SetRect(void *o, u16 a, u16 b, s32 c, u16 d);
extern void UiObj_ShowTree(void *o);

void UiWindow_BuildBattleClearSequence(O *o)
{
    u32 v;
    u32 t;

    {
    u32 w = ResourceLoad_GetFilePayloadByKey(o->fb0, gUiWindowBattleClearPayloadKeyStorage);
    R *r = &o->r;
    o->r.b0 = 0;
    r->f4 = UiWindow_CreateBattleClearSequenceChild;
    r->f8 = w;
    r->hc = 0;
    r->be = 0;
    r->bf = 0;
    r->f10 = &o->fb4;
    }
    UiSequence_SetCommandBuffer(o, (u8 *)o + 0xbc, 0x18);
    if (o->fb4 == 0) {
        v = 0x5a;
    } else {
        v = 0x3c;
    }
    t = ResourceLoad_GetPayloadByIndex(o->fb0, 1);
    o->f1a0 = t;
    o->h1a4 = 0;
    o->h1a6 = 0x1e;
    UiSequence_AppendCommand(o, 0xb, (u32)&o->r);
    UiSequence_AppendCommand(o, 0x15, t);
    UiSequence_AppendCommand(o, 5, v);
    UiSequence_AppendCommand(o, 6, 3);
    UiSequence_AppendCommand(o, 0x17, (u32)&o->f1a0);
    UiSequence_AppendCommand(o, 0xc, 0);
    UiSequence_AppendCommand(o, 0xd, 0);
    UiSequence_AppendCommand(o, 0xa, 0);
    UiObj_SetRect(o, 0, 0, 0x100, 0xc0);
    UiObj_ShowTree(o);
}
