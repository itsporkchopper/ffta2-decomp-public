#include "types.h"

typedef struct { u8 pad[0xc]; u8 *f0c; u32 f10; u32 f14; u32 f18; } A;
typedef struct { A *f0; u8 *f4; } B;

extern void func_0207d910(void *a, void *b, void *c);
extern void func_0207d8b0(u32 a, void *b, u32 c, void *d, u32 e, void *f, u32 g, u32 h);
extern s32 func_0201f188(void *p);

s32 func_0207db24(void *a, B *b) {
    u8 buf[8];
    func_0207d910(a, b->f4, a);
    func_0207d8b0(b->f0->f14, a, *(u32 *)(b->f0->f0c + 0x38), b->f4, 0, buf, b->f0->f18, 0xff);
    return func_0201f188(b);
}
