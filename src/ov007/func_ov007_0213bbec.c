#include "types.h"

extern void func_02009594(void *, int, int);
extern void func_020b1cfc(int, int, void *, void *);
extern void func_ov007_0213b45c(void);

typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 pad3;
    u16 f4;
    u8 pad6[0xb];
    u8 f11;
    u8 pad12[0xe];
} Msg;

void func_ov007_0213bbec(u16 a, u8 b)
{
    struct { u32 x; Msg *p; u32 y; } w;
    Msg m;
    func_02009594(&m, 0, 0x20);
    m.f0 = 1;
    m.f1 = 5;
    m.f2 = 3;
    m.f4 = a;
    m.f11 = b;
    w.p = &m;
    func_020b1cfc(0, 0x408, func_ov007_0213b45c, &w);
}
