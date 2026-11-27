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
extern void func_0205384c(s32 w);
extern void EventMessage_InitBorrowedTextRecord(void *a, s32 b, void *buf);
extern void func_02053788(s32 w, void *buf);
void func_020e6130(O *o, void *a, s32 b)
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
            func_0205384c(o->wdc);
        }
        if (a != 0) {
            EventMessage_InitBorrowedTextRecord(a, b, buf);
            func_02053788(o->wdc, buf);
        }
    }
    o->fac = a;
    o->fb0 = b;
    o->hb4 = 0xffff;
}
