#include "types.h"

typedef struct { u8 pad[0xc]; void (*cb)(s32); } TaskContextAccess;

typedef struct {
    u32 a;
    u32 b;
    u32 c;
    u32 d;
    u16 e;
    u16 f;
    u32 pad;
    u32 g;
    u32 h;
    u32 f0 : 1;
    u32 f1 : 1;
    u32 f2 : 1;
    u32 f3 : 1;
} MessageWindowConfig;

typedef struct { u32 w[4]; } MessageRecordAccess;

extern void Msg_CopyRecord(u16 a, MessageRecordAccess *u);
extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern u32 Obj_CreateMessageWindow(MessageWindowConfig *t, MessageRecordAccess *u);
extern void Obj_RequestOpenById(u32 h);
extern s32 Obj_GetStateById(u32 h);

u32 SaveMenu_OpenMessageWindow(TaskContextAccess *self, u32 id, s16 c)
{
    MessageRecordAccess messageRecord;
    MessageWindowConfig windowConfig;
    u32 windowId;
    s32 one = 1;
    s32 zero = 0;

    Msg_CopyRecord((u16)id, &messageRecord);
    MI_CpuFill8(&windowConfig, 0, 0x24);
    windowConfig.a = 1;
    windowConfig.g = 0;
    windowConfig.f3 = 1;
    windowConfig.e = 0x7fff;
    windowConfig.f = c;
    windowConfig.f0 = 0;
    windowConfig.f1 = 0;
    windowConfig.f3 = 1;
    windowConfig.d = 0;
    windowConfig.h = 1;
    windowConfig.b = 0;
    windowConfig.a = 1;
    windowConfig.g = 0;
    windowConfig.c = 1;
    windowId = Obj_CreateMessageWindow(&windowConfig, &messageRecord);
    Obj_RequestOpenById(windowId);
    for (;;) {
        if (Obj_GetStateById(windowId) == 2) break;
        self->cb(1);
    }
    return windowId;
}
