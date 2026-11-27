#include "types.h"
typedef struct {
    u8 pad[0x80];
    u8 b80;
    u8 pad2[0xa3 - 0x81];
    u8 ba3;
    u8 pad3[0xac - 0xa4];
    void *fac;
    s32 fb0;
    u16 hb4;
    u8 pad4[0xdc - 0xb6];
    s32 wdc;
} O;
extern void Obj_ClearWindowTextById(s32 w);
extern void Msg_CopyRecord(u32 id, void *buf);
extern void Obj_SetWindowTextById(s32 w, void *buf);
void UiWindow_SetLoadedRequestMessageId(O *o, u32 id)
{
    u8 buf[16];
    if (o == 0) {
        return;
    }
    if (o->b80 != 0x83) {
        return;
    }
    if (o->ba3 != 0 && o->wdc != -1) {
        if (!(o->fac == 0 && o->hb4 == 0xffff)) {
            Obj_ClearWindowTextById(o->wdc);
        }
        if (id != 0xffff) {
            Msg_CopyRecord(id, buf);
            Obj_SetWindowTextById(o->wdc, buf);
        }
    }
    o->hb4 = id;
    o->fac = 0;
}
