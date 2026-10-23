#include "types.h"
typedef struct { u8 pad[0x3dd8]; u32 f3dd8; } B;
typedef struct {
    u8 pad[0x5fa0];
    B *f5fa0; u8 pad1[8]; s32 f5fac; s32 f5fb0; u8 pad2[4];
    void *f5fb8; void *f5fbc; void *f5fc0; void *f5fc4;
} C;
extern void func_02009594(void *p, s32 v, s32 n);
extern s32 func_020492ac(s32 a, s32 b, s32 c, u32 d);
extern void func_0203da34(void);
extern void func_0203da58(void);
extern void func_020a24f8(void);
extern void func_020a2738(void);
void func_0203da7c(C *c, B *b)
{
    func_02009594(c, 0, 0x5fcc);
    c->f5fa0 = b;
    c->f5fac = func_020492ac(0, 0x1000, 8, b->f3dd8);
    c->f5fb0 = func_020492ac(0, 0x1000, 8, b->f3dd8);
    c->f5fb8 = (void *)func_0203da34;
    c->f5fbc = (void *)func_0203da58;
    c->f5fc0 = (void *)func_020a24f8;
    c->f5fc4 = (void *)func_020a2738;
}
