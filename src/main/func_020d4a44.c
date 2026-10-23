#include "types.h"

typedef struct { s32 f0 : 1; s32 f1 : 1; } Fl;
typedef struct {
    u8 p0[0x38];
    u8 f38;
    u8 p39[7];
    Fl fl;
    u8 p44[0x28];
    void *p6c;
    void *p70;
    u8 p74[0xc];
    u32 f80;
    u32 f84;
    u8 f88[8];
    u8 f90[8];
} S;

extern const char data_0211dba4[];
extern s32 func_0208f8b8(void);
extern void func_02006be8(u8 *, const char *, u32);
extern void *func_020a40c0(void *, u8 *, s32);
extern s32 func_020a3f2c(void *);
extern void func_0201f188(void *);
extern u32 func_020d47a8(S *, u32, void *);

u32 func_020d4a44(S *s)
{
    u32 a = 1;
    u32 b = 1;
    u8 buf[0x40];

    if (s->fl.f0) {
        if (func_0208f8b8() != 0) {
            func_02006be8(buf, data_0211dba4, s->f38);
            s->p70 = func_020a40c0(s->p6c, buf, 4);
            s->fl.f0 = 0;
            s->fl.f1 = 1;
        } else {
            return 0;
        }
    }
    if (s->fl.f1) {
        if (func_020a3f2c(s->p70) == 0) {
            return 0;
        }
        if (s->p6c != 0) {
            func_0201f188(s->p6c);
        }
        s->p6c = 0;
        s->fl.f1 = 0;
    }
    if (s->f80 != 0) {
        a = func_020d47a8(s, s->f80, s->f88);
    }
    if (s->f84 != 0) {
        b = func_020d47a8(s, s->f84, s->f90);
    }
    return a != 0 && b != 0;
}
