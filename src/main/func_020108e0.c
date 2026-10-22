#include "types.h"
typedef struct { u16 f0; u8 pad2[3]; u8 a : 1; u8 b : 1; u8 rest : 6; u16 f6; u32 f8; } Hdr;
extern u32 func_0201085c(void);
u32 func_020108e0(void) {
    u32 r = 0;
    if (func_0201085c() != 0) {
        Hdr *h = (Hdr *)0x027ffc30;
        r = h->f6;
    }
    return r;
}
