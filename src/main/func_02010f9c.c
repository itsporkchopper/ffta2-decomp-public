#include "types.h"
#pragma opt_common_subs off

typedef struct Req Req;
struct Req {
    u32 (*f0)(Req *);
    void (*f1)(Req *);
    u32 r;
    u32 pad[6];
};

typedef struct Obj {
    u8 pad[0xc0];
    Req *c0;
} Obj;

extern void func_02009594(void *p, u32 v, u32 n);
extern u32 func_02008b2c(void);
extern void func_02008b40(u32 s);
extern void func_020072d4(u32 n);
extern void func_02007130(void);
extern struct { u32 a; u8 pad[0x22]; u8 b; } data_02121568;

void func_02010f9c(Obj *self)
{
    Req req;
    u32 s;
    void (*f1)(Req *);
    for (;;) {
        func_02009594(&req, 0, 0x24);
        s = func_02008b2c();
        if (self->c0 == 0) {
            do {
                func_020072d4(0);
            } while (self->c0 == 0);
        }
        req = *self->c0;
        func_02008b40(s);
        if (req.f0 != 0) {
            req.r = req.f0(&req);
        }
        s = func_02008b2c();
        f1 = req.f1;
        data_02121568.b = 0;
        if (f1 != 0) {
            f1(&req);
        }
        if (data_02121568.a == 0) break;
        self->c0 = 0;
        func_02008b40(s);
    }
    func_02007130();
}
