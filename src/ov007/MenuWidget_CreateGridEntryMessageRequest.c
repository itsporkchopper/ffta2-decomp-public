#pragma opt_propagation off
#include "types.h"

typedef struct Tb { u16 v[2][6]; } Tb;

typedef struct Q {
    u32 w0;
    u32 w4;
    u32 w8;
    u32 wc;
    s16 h10;
    s16 h12;
    u32 w14;
    u32 w18;
    u32 w1c;
    s32 b0 : 1;
    s32 b1 : 1;
    s32 b2 : 1;
    s32 b3 : 1;
    s32 pad20 : 28;
    u16 h24;
    u16 pad26;
    u8 *p28;
    u16 h2c;
    u32 w30;
} Q;

extern Tb gMenuWidgetEntryGridChoiceMessageIdStorage;
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern BOOL MenuWidget_HasNonzeroEntryResultCode(u32 id);
extern BOOL MenuWidget_HasAlternateEntryGridMessage(u32 id);
extern u32 MenuWidget_GetEntryDisplayVariant(u32 id);
extern u8 *UiWindow_CreateMessageRequest(Q *q);
extern void UiWindow_OpenRequest(u8 *object);

void MenuWidget_CreateGridEntryMessageRequest(u8 *p)
{
    Q q;
    Tb t;
    u32 id;
    u32 r6;
    u32 r5;

    t = gMenuWidgetEntryGridChoiceMessageIdStorage;
    if (*(u32 *)(p + 0x728) != 0) {
        return;
    }
    id = *(u16 *)(p + 0x88 + *(s16 *)(p + 0x704) * 4);
    if (id == 0xffff) {
        return;
    }
    if (MenuWidget_HasNonzeroEntryResultCode(id) == 0) {
        return;
    }
    r6 = MenuWidget_GetEntryDisplayVariant(id);
    if (r6 == 0) {
        return;
    }
    r5 = 0;
    if (MenuWidget_HasAlternateEntryGridMessage(id) != 0) {
        r5 = 1;
    }
    MI_CpuFill8(&q, 0, 0x34);
    q.p28 = p;
    q.h24 = t.v[r5][r6];
    q.h2c = 0x803;
    MI_CpuFill8(&q, 0, 0x24);
    {
        u32 active = 1;
        u32 inactive = 0;
        q.wc = inactive;
        q.w1c = active;
        q.b3 = 1;
        q.h12 = 0x8b;
        q.h12 -= 0x10;
        q.h12 -= 0x28;
        q.h10 = 0x7fff;
        q.w4 = inactive;
        q.w8 = active;
        q.w0 = active;
        q.h12 /= 2;
        q.w18 = inactive;
    }
    {
        u8 *object = UiWindow_CreateMessageRequest(&q);
        *(u8 **)(p + 0x728) = object;
        UiWindow_OpenRequest(object);
    }
}
