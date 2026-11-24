#include "types.h"
typedef struct S { u8 pad[4]; void (*f4)(struct S *); u8 pad2[2]; u8 fa; } S;
typedef struct { s32 f0; s32 f4; u8 f8; u8 f9; u8 fa; u8 fb; u8 fc; u8 pad[3]; S *f10; s32 f14; } E;
extern E gUiResourceLoadRequests[];
extern s32 func_020a3bfc(E *);
extern void func_020a3c1c(E *);
extern void func_020a3c40(E *);
extern void func_020a3c78(E *);
extern void func_020a3250(s32, s32, u32);
extern void func_020a391c(s32, S *);
extern void func_020a39c0(s32, u8 *, E *);
extern s32 func_020a34f8(s32, s32);
void func_020a3d54(void) {
    E *e;
    s32 i;
    S *s;
    e = gUiResourceLoadRequests;
    i = 0;
    goto cond;
body:
    switch (e->f8) {
    case 1:
        if (func_020a3bfc(e) == 0) break;
        func_020a3c1c(e);
        switch (e->fa) {
        case 1:
            func_020a3250(e->f14, e->f4, e->fc);
            e->f8 = 2;
            break;
        case 2:
        case 4:
            func_020a391c(e->f4, e->f10);
            if (e->fa == 4) {
                func_020a39c0(e->f4, &e->fc, e);
            }
            s = e->f10;
            if (s != 0) {
                s->fa--;
                if (s->fa == 0 && s->f4 != 0) {
                    s->f4(s);
                }
            }
            func_020a3c40(e);
            break;
        }
        break;
    case 2:
        if (e->fa != 1 && e->fa != 3) break;
        if (func_020a34f8(e->f14, 0) == 0) break;
        s = e->f10;
        if (s != 0) {
            s->fa--;
            if (s->fa == 0 && s->f4 != 0) {
                s->f4(s);
            }
        }
        func_020a3c78(e);
        func_020a3c40(e);
        break;
    case 3:
        if (e->f9 != 1 && e->f9 != 2) break;
        if (func_020a3bfc(e) == 0) break;
        func_020a3c1c(e);
        func_020a3c78(e);
        func_020a3c40(e);
        break;
    }
    i++;
    e++;
cond:
    if (i < 0x14) goto body;
}
