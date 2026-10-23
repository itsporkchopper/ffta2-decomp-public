#include "types.h"

typedef struct O {
    u8 pad0[4]; s16 f04; s16 f06; u32 f08; u8 *s; u8 pad1[8]; u32 f18;
} O;
typedef struct St { u32 w0; u32 w4; u8 *w8; u32 rest[3]; } St;

extern s32 func_0204a954(s32 c);
extern s32 func_0204a984(s32 c);
extern u8 *func_0204a9a0(u8 *p);
extern u32 func_0204ab30(u8 *s);
extern s32 func_0204af24(u8 *out, St *st);
extern void func_02009594(void *p, s32 v, s32 n);
extern void func_0204cdf4(O *o, u32 cnt, u8 *buf, s32 flag);

void func_0204d344(O *o)
{
    u8 buf[0x40];
    St st;
//DECL_BEGIN
    u32 i;
    u32 pos;
    u32 cnt;
    u32 len;
    s32 flag;
    s32 r;
    s32 a0;
    s32 a1;
    u32 a2;
    u32 a3;
    vu32 *P;
//DECL_END
    i = 0;
    pos = 0;
    cnt = 0;
    len = func_0204ab30(o->s);
    flag = 0;
    goto cond;
body:
    if (func_0204a954(o->s[i]) != 0) {
        switch (func_0204a984(o->s[i]) - 10) {
        case 0:
            func_02009594(&st, 0, 0x18);
            st.w0 = 8;
            st.w8 = func_0204a9a0(o->s + i);
            r = func_0204af24(buf + pos, &st) - 1;
            pos += r;
            cnt += r;
            i += 2;
            goto cond;
        case 1:
            buf[pos] = o->s[i];
            buf[pos + 1] = o->s[i + 1];
            i += 2;
            pos += 2;
            flag = 1;
            cnt++;
            goto cond;
        case 2:
        case 3:
        case 5:
            buf[pos] = o->s[i];
            buf[pos + 1] = o->s[i + 1];
            i += 2;
            pos += 2;
            cnt++;
            goto cond;
        default:
            i += 2;
            goto cond;
        }
    } else {
        buf[pos] = o->s[i];
        cnt++;
        i++;
        pos++;
    }
cond:
    if (i < len) goto body;
    P = (vu32 *)0x4000440;
    P[0] = 1;
    P[1] = 0;
    a1 = o->f06;
    a0 = o->f04;
    a2 = o->f08;
    P[0x30 / 4] = a0;
    P[0x30 / 4] = a1;
    P[0x30 / 4] = a2;
    a3 = o->f18;
    P[0x2c / 4] = a3;
    P[0x2c / 4] = a3;
    P[0x2c / 4] = 0x1000;
    func_0204cdf4(o, cnt, buf, flag);
    P[2] = 1;
}
