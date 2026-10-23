#include "types.h"
typedef struct { u32 w[24]; } B;
extern u32 *func_02093bfc(void);
extern void func_02009594(void *, u32, u32);
extern void func_0209c888(void *);
void func_02091da0(u32 i)
{
    B b;
    u32 *p = func_02093bfc();
    u32 r = (u32)p + p[i];
    func_02009594(&b, 0, 0x60);
    b.w[4] = 0;
    b.w[5] = r;
    func_0209c888(&b);
}
