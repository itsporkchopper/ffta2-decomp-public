#include "types.h"

typedef struct {
    u8 pad[0xc];
    void (*fn)(u32 a);
} Obj;

typedef struct {
    u32 f0;
    u32 f4;
    u32 f8;
    u32 fc;
    s16 f10;
    s16 f12;
    u32 f14;
    u32 f18;
    u32 f1c;
    u32 bit0 : 1;
    u32 bit1 : 1;
    u32 bit2 : 1;
    u32 bit3 : 1;
} Cfg;

extern void Msg_CopyRecord(u16 a, void *b);
extern void MI_CpuFill8(void *a, u32 b, u32 c);
extern u32 Obj_CreateMessageWindow(Cfg *a, void *b);
extern void Obj_SetWindowFrameColorPreset(u32 a, u32 b);
extern void Obj_RequestOpenById(u32 a);
extern s32 Obj_GetStateById(u32 a);
extern u32 Pad_GetPressed(void);
extern u32 Touch_GetFlags(void);
extern s32 Touch_GetPos(u8 *a, u8 *b);
extern void Obj_CloseAndDestroy(Obj *a, u32 *b, u32 c);

void WorldMap_ShowMessageWaitInput(Obj *obj, u32 a, s16 b)
{
    u8 x;
    u8 y;
    u32 h;
    u32 buf[4];
    Cfg cfg;
    u32 r10;
    u32 r9;
    u32 k;

    Msg_CopyRecord((u16)a, buf);
    MI_CpuFill8(&cfg, 0, 0x24);
    cfg.f0 = 1;
    cfg.f18 = 0;
    cfg.bit3 = 1;
    cfg.f10 = 0x7fff;
    cfg.f1c = 1;
    cfg.bit0 = 1;
    cfg.f12 = b;
    cfg.f4 = 0;
    cfg.bit1 = 0;
    cfg.fc = 2;
    cfg.f0 = 1;
    cfg.f8 = 1;
    h = Obj_CreateMessageWindow(&cfg, buf);
    Obj_SetWindowFrameColorPreset(h, 0);
    Obj_RequestOpenById(h);
    k = 1;
    for (;;) {
        if (Obj_GetStateById(h) == 2) {
            break;
        }
        obj->fn(k);
    }
    obj->fn(0x1e);
    while (1) {
        r10 = Pad_GetPressed();
        r9 = Touch_GetFlags();
        if (Touch_GetPos(&x, &y) != 0) {
            if (r9 & 2) {
                r10 = 1;
            }
        }
        if (r10 & 3) {
            break;
        }
        obj->fn(1);
    }
    Obj_CloseAndDestroy(obj, &h, 0);
}
