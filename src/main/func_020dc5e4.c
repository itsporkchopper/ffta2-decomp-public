#include "types.h"

typedef struct {
    u8 pad[0x7c];
    u8 b7c;
    u8 pad7d[3];
    void *f80;
} O;

typedef struct {
    u32 f0;
    u32 f4;
} Msg;

typedef struct { u32 pad[3]; void *fc; } G1;

extern G1 data_02131644;
extern const u8 data_0211b044[];

extern void *func_020e501c(const void *a, s32 b, void *c);
extern void ResourceLoad_RequestDestroy(void *p);
extern void UiObj_RequestDestroy(void *o);
extern u32 Stub_ReturnZero(void *o, s32 v);
extern s32 func_020bd420(u32 v);
extern void *func_020cb2cc(u32 v);
extern void func_020dc4f0(void *p, u32 i);

u32 func_020dc5e4(O *o, Msg *m)
{
    switch (m->f0) {
    case 1:
        o->b7c = m->f4;
        o->f80 = func_020e501c(data_0211b044, 1, o);
        data_02131644.fc = o;
        break;
    case 7:
        if (func_020bd420(o->b7c) != 0) {
            void *p = func_020cb2cc(o->b7c);
            u8 i = 0;
            goto cond;
        body:
            func_020dc4f0(p, i);
            i++;
        cond:
            if (i < 4) goto body;
        }
        UiObj_RequestDestroy(o);
        break;
    case 2:
        if (o->f80 != 0) {
            ResourceLoad_RequestDestroy(o->f80);
            o->f80 = 0;
        }
        data_02131644.fc = 0;
        break;
    default:
        return Stub_ReturnZero(o, 0);
    }
    return 0;
}
