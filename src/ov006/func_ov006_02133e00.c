#include "types.h"

typedef struct C {
    u8 pad[0xc];
    void (*cb)(s32);
} C;

typedef struct G {
    u8 pad0[0x448];
    u8 f448[0x24];
    u8 f46c[0x24];
    u8 f490[0x28];
    u8 f4b8[1];
} G;

extern G *data_ov006_02136200;
extern void func_02101da8(void *);
extern void func_0210206c(void *, s32);
extern void func_021023e4(void *, s32);
extern s32 func_02101e54(void *);
extern s32 func_0210219c(void *);
extern s32 func_02102514(void *);

void func_ov006_02133e00(C *c)
{
    func_02101da8(data_ov006_02136200->f448);
    func_0210206c(data_ov006_02136200->f46c, 0);
    func_021023e4(data_ov006_02136200->f490, 0);
    func_021023e4(data_ov006_02136200->f4b8, 2);
w:
    if (func_02101e54(data_ov006_02136200->f448) == 0
        || func_0210219c(data_ov006_02136200->f46c) == 0
        || func_02102514(data_ov006_02136200->f490) == 0
        || func_02102514(data_ov006_02136200->f4b8) == 0) {
        c->cb(1);
        goto w;
    }
}
