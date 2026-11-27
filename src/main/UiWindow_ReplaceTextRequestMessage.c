#include "types.h"

extern void UiWindow_QueueTextMessageId(u8 *o, u32 v);
extern void Obj_ClearFramedWindowTextById(s32 h);
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern void Msg_GetString(u32 a, void *b, void *c);
extern void Obj_SetFramedWindowTextLinesById(s32 h, void *p);

void UiWindow_ReplaceTextRequestMessage(u8 *o, u16 v)
{
    u8 buf[0x510];
    if (o == 0) return;
    if (o[0x80] != 0x80) return;
    if (*(s32 *)(o + 0xf4) == -1) {
        o[0xd0] = 0;
        UiWindow_QueueTextMessageId(o, v);
        return;
    }
    if (o[0xd0] != 1) return;
    Obj_ClearFramedWindowTextById(*(s32 *)(o + 0xf4));
    MI_CpuFill8(buf, 0, 0x510);
    buf[0] = 1;
    *(u16 *)(o + 0xd2) = v;
    Msg_GetString(*(u16 *)(o + 0xd2), buf + 4, buf + 0x404);
    Obj_SetFramedWindowTextLinesById(*(s32 *)(o + 0xf4), buf);
}
