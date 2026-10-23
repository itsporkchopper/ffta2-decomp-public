#include "types.h"

typedef struct {
    u32 a : 8;
    u32 b : 8;
    u32 c : 8;
    u32 d : 1;
    u32 e : 1;
    u32 rest : 6;
} W;

typedef struct { u16 id; u16 x; u32 y; } Ent;
typedef struct { u32 pad[8]; u32 flag : 1; } Rec;

extern s32 func_020b4e18(s32 o, s32 n);
extern Ent *func_0201f134(s32 a, s32 b, s32 c, s32 d);
extern void func_0201f188(void *p);
extern void func_02009594(void *p, s32 v, s32 n);
extern s32 func_020b6b4c(s32 a, void *p, s32 o, W *w);
extern Rec *func_020cb068(s32 id);
extern void func_020b82fc(s32 a, s32 b, s32 c, s32 d, s32 e);

static inline BOOL z6(s32 a) { return func_020b4e18(a, 6) == 0; }

void func_020b851c(s32 a, s32 b, s32 c)
{
    Ent *buf;
    W w;
    u16 i;
    u32 n;
    u16 id;

    if (z6(a)) {
        return;
    }
    buf = func_0201f134(8, 0x100, 2, 0);
    func_02009594(&w, 0, 4);
    w.d = 0;
    w.e = 0;
    w.b = 0;
    w.a = func_020b4e18(a, 0xa);
    n = func_020b6b4c(0x20, buf, a, &w);
    i = 0;
    goto cond;
body:
    id = buf[i].id;
    if (id >= 1 && id <= 0x335) {
        Rec *r = func_020cb068(id);
        if (r->flag == 0 && b == 0) {
        } else {
            func_020b82fc(a, 0xa, id, 0, c);
        }
    }
    i++;
cond:
    if (i < n) goto body;
    func_0201f188(buf);
}
