#include "types.h"
typedef struct { u16 f0; u8 pad2[3]; u8 a : 1; u8 b : 1; u8 rest : 6; u16 f6; u32 f8; } Hdr;
typedef struct { u32 f0; u32 f4; } S;
extern struct { u8 pad[6]; u16 f6; } data_02121388;
extern void func_02010a8c(u32, S *);
extern void func_02010a10(S *);
extern void func_02010a58(S *);
extern void func_02010ae8(u32, S *);
BOOL func_02010904(void) {
    S s2;
    S s1;
    u32 r = 1;
    Hdr *h = (Hdr *)0x027ffc30;
    u8 *rom;
    u32 c;
    if (h->f0 == 0xffff) return 0;
    if (h->b == 1) return 0;
    func_02010a8c(data_02121388.f6, &s2);
    func_02010a10(&s1);
    rom = (u8 *)0x8000000;
    c = rom[0xb2];
    if (c == 0x96) {
        if (h->f0 != *(u16 *)(rom + 0xbe)) goto fail;
    }
    if (c != 0x96) {
        if (h->f0 != *(u16 *)0x801fffe) goto fail;
    }
    if (h->f8 != *(u32 *)(rom + 0xac) && h->a != 0) {
fail:
        r = 0;
        h->b = 1;
    }
    func_02010a58(&s1);
    func_02010ae8(data_02121388.f6, &s2);
    return r;
}
