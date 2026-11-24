#include "types.h"

typedef struct {
    u8 pad0[0x1c];
    u32 f1c_0 : 1;
    u32 f1c_1 : 1;
} E;

typedef struct {
    u32 f0;
    E *e;
    u8 pad8[0xc];
    u16 h14;
    u16 h16;
    s32 f18;
    s32 f1c;
    s32 f20;
    u16 h24;
    u8 b26;
    u8 b27;
} O;

extern void Msg_GetString(u32 a, s32 *b, s32 *c);
extern void Heap_FreeById(s32 a, s32 *b);
extern u32 func_0204aa60(s32 a);
extern s32 Heap_AllocById(s32 a, u32 b);
extern s32 func_020b01b0(O *o);
extern void *func_020aff7c(O *o);
extern void func_0204d4f8(void *a, s32 b, s32 c, s32 d);
extern void func_020b01dc(O *o);

void UiText_SetMessage(O *o, u32 a)
{
    if (a == 0xffff) {
        o->f20 = 0;
        o->f1c = 0;
        return;
    }
    Msg_GetString(a, &o->f20, &o->f1c);
    if (o->e->f1c_1 == 0) {
        if ((o->b27 & 1) == 0) {
            if (o->f18 != -1) {
                Heap_FreeById(1, &o->f18);
                o->f18 = -1;
            }
            o->f18 = Heap_AllocById(1, func_0204aa60(o->f20) << 6);
        }
        o->h14 = 0;
    }
    if (func_020b01b0(o) != 0) {
        return;
    }
    func_0204d4f8(func_020aff7c(o), o->f20, o->f1c, 0);
    func_020b01dc(o);
}
