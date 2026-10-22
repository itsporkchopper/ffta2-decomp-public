#include "types.h"

typedef struct {
    u32 a;
    u32 b;
    u32 c;
    u32 d;
    u32 e;
    u32 f;
    s8 st;
    u8 pad[3];
} E;

struct P {
    u8 pad[0x16];
    u8 lo : 4;
    u8 hi : 4;
};

typedef struct {
    u8 pad0[2];
    u8 lo : 4;
    u8 hi : 4;
    u8 pad3[0x1d];
    struct P *ptrs[0x80];
} R;

extern u8 data_02127f28[];
extern void func_02009594(void *, u32, u32);
extern R *func_020278d8(void *);
extern u32 func_0204a244(u32);
extern void func_020304dc(u32, u32);
extern void func_0204a254(u32);

void func_02023938(E *e)
{
    u8 buf[0x24c];
    R *r;
    s32 i;

    func_02009594(buf, 0, 0x24c);
    buf[0] = 3;
    *(u16 *)(buf + 4) = e->b;
    r = func_020278d8(buf);
    if (r == 0) {
        return;
    }
    e->c = (u32)r;
    func_020304dc(func_0204a244(e->e), e->f);
    func_0204a254(e->e);
    i = 0;
    goto cond;
body:
    if (r->ptrs[i] != 0) {
        r->hi = r->ptrs[i]->hi;
        goto done;
    }
    i++;
cond:
    if (i < 0x80) goto body;
done:
    e->st = 5;
    data_02127f28[0xe4] = 0;
}
