#include "types.h"
#pragma opt_strength_reduction off

typedef struct {
    u16 id;
    u16 sub;
} E;

typedef struct {
    u8 p0[0x18];
    u32 f18;
} Q;

typedef struct {
    u8 p0[4];
    u32 f4;
} A;

typedef struct {
    u8 p0[2];
    u16 f2;
    u8 p1[2];
    u16 f6;
} B;

typedef struct {
    u8 p0[8];
    u8 *f8;
} T;

typedef struct {
    u8 a;
    u8 pad[3];
    u32 b;
    u32 c;
    u32 d;
} Buf;

typedef struct {
    u8 p0[0x7c];
    u8 p1[6];
    u8 f82;
    u8 p2[0x20];
    u8 fa3;
    s32 fa4;
    u32 fa8_0 : 6;
    u32 fa8_6 : 1;
    u32 fa8_r : 25;
    void *fac;
    void *fb0;
    u8 fb4;
    u8 pb5;
    E e[1];
    u8 pe[0x12];
    u32 fcc;
    u32 fd0;
    u8 pd4[8];
    Q *fdc;
    u8 *fe0;
    T *fe4;
    void *fe8;
} O;

extern void *ResourceLoad_GetPayloadByIndex(void *h, s32 i);
extern void *Heap_AllocById(s32 a, s32 b);
extern s32 Graphics_CalculateDisplayPaletteBufferSize(void *a, void *b);
extern s32 Graphics_CalculateDisplayInstanceStorageSize(void *a, void *b);
extern s32 Text_GetLineListBufferSize(s32 n);
extern void *Mem_AllocFromHeap(s32 a, s32 b, s32 c, s32 d);
extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern void Text_InitLineList(void *a, s32 n, s32 c);
extern void Graphics_InitializeDisplayInstance(void *a, void *b, void *c, void *d, void *e);
extern void Graphics_ExchangeDisplayLineList(void *a, void *b);
extern void *Graphics_FindDisplayInstanceNode(void *a, s32 b);
extern void EventScript_ReadSelectedMessageRecord(Buf *b);
extern void Text_SetLineListEntry(void *a, void *b, u32 c, u32 d, s32 e, s32 f);
extern void Text_SetLineListEntryFromMessage(void *a, void *b, s32 c, s32 d);
extern T *Task_Create(s32 a, void *f, s32 b, s32 c);
extern void UiWindow_DrawResourceRequestTask(void);

void UiWindow_InitializeResourceRequestDisplay(O *o)
{
    Buf buf;
    A *r4;
    B *r5;
    s32 f = 0;
    s32 r7;
    s32 r1;
    s32 total;
    u8 *r8;
    s32 i;
    r4 = ResourceLoad_GetPayloadByIndex(o->fe8, f);
    r5 = ResourceLoad_GetPayloadByIndex(o->fe8, 1);
    o->fd0 = r4->f4;
    o->fcc = f;
    o->fac = Heap_AllocById(1, r5->f2 << 4);
    r7 = Graphics_CalculateDisplayPaletteBufferSize(r4, r5);
    r7 += r5->f6 << 4;
    o->fb0 = Heap_AllocById(9, r7);
    r7 = Graphics_CalculateDisplayInstanceStorageSize(r4, r5);
    if (r7 & 3) {
        r7 += 4 - (r7 & 3);
    }
    r1 = 0;
    if (o->fb4 != 0) {
        r1 = Text_GetLineListBufferSize(o->fb4);
        f = 1;
    }
    total = r7 + r1;
    r8 = Mem_AllocFromHeap(6, total >= 0 ? total : -total, 5, 1);
    MI_CpuFill8(r8, 0, total);
    o->fdc = (Q *)r8;
    o->fe0 = 0;
    if (f) {
        o->fe0 = (u8 *)o->fdc + r7;
        Text_InitLineList(o->fe0, o->fb4, 3);
    }
    Graphics_InitializeDisplayInstance(o->fdc, r4, r5, o->fac, o->fb0);
    if (f) {
        Graphics_ExchangeDisplayLineList(o->fdc, o->fe0);
        i = 0;
        goto cond;
    body:
        if (o->e[i].id != 0xffff) {
            r8 = Graphics_FindDisplayInstanceNode(o->fdc, o->e[i].sub);
            if (r8 != 0) {
                if (o->e[i].id == 0xfffe) {
                    EventScript_ReadSelectedMessageRecord(&buf);
                    Text_SetLineListEntry(o->fdc, r8, buf.b, buf.c, 0, buf.a);
                } else {
                    Text_SetLineListEntryFromMessage(o->fdc, r8, o->e[i].id, 0);
                }
            }
        }
        i++;
    cond:
        if (i < o->fb4) {
            goto body;
        }
    }
    o->fdc->f18 = o->f82;
    o->fe4 = Task_Create(3, UiWindow_DrawResourceRequestTask, 0, 0xb5);
    o->fe4->f8 = (u8 *)&o->fb4;
    o->fa3 = 1;
    o->fa4 = o->fa4;
    o->fa8_6 = 0;
}
