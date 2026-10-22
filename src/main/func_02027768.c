#include "types.h"

typedef struct B { u8 pad[0x38]; } B;
extern void *data_021289dc;
extern void *data_02128b60;
extern void *data_02128f30;
extern void *data_02128b80;
extern void func_02029060(void);
extern void func_02038dc4(void);
extern void func_0202f69c(void);
extern void func_02030454(B *n);

void func_02027768(B *n)
{
    if (n == 0) return;
    data_021289dc = n;
    data_02128b60 = (u8 *)n + 0x38;
    func_02029060();
    data_02128f30 = (u8 *)n + 0x40;
    func_02038dc4();
    data_02128b80 = (u8 *)n + 0x88;
    func_0202f69c();
    func_02030454(n);
}
