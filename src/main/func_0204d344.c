#include "types.h"

typedef struct O {
    u8 pad0[4]; s16 f04; s16 f06; u32 f08; u8 *s; u8 pad1[8]; u32 f18;
} O;
typedef struct St { u32 w0; u32 w4; u8 *w8; u32 rest[3]; } St;

extern s32 Text_IsControlCode(s32 c);
extern s32 Text_GetControlCode(s32 c);
extern u8 *Text_GetControlArgument(u8 *p);
extern u32 Text_GetLineLength(u8 *s);
extern s32 func_0204af24(u8 *out, St *st);
extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern void func_0204cdf4(O *o, u32 cnt, u8 *buf, s32 flag);

static inline void gx3(vu32 *P, s16 a, s16 b, u32 c){ P[0x30/4]=a; P[0x30/4]=b; P[0x30/4]=c; }
static inline void gx3b(vu32 *P, u32 a, u32 b, u32 c){ P[0x2c/4]=a; P[0x2c/4]=b; P[0x2c/4]=c; }
void func_0204d344(O *o)
{
    u8 buf[0x40];
    St st;
    u32 a2;
    s32 a1;
    u32 k;
    u32 cnt;
    u32 len;
    s32 r;
    vu32 *P;
    u32 a3;
    u32 i;
    s32 flag;
    u32 j;
    s32 a0;
    u32 pos;
    i = 0;
    pos = 0;
    cnt = 0;
    len = Text_GetLineLength(o->s);
    flag = 0;
    goto cond;
body:
    if (Text_IsControlCode(o->s[i]) != 0) {
        switch (Text_GetControlCode(o->s[i]) - 10) {
        case 0:
            MI_CpuFill8(&st, 0, 0x18);
            st.w0 = 8;
            st.w8 = Text_GetControlArgument(o->s + i);
            r = func_0204af24(buf + pos, &st) - 1;
            pos += r;
            cnt += r;
            i += 2;
            goto cond;
        case 1:
            buf[pos++] = o->s[i++];
            buf[pos++] = o->s[i++];
            flag = 1;
            cnt++;
            goto cond;
        case 2:
        case 3:
        case 5:
            buf[pos++] = o->s[i++];
            buf[pos++] = o->s[i++];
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
    gx3(P, o->f04, o->f06, o->f08);
    a3 = o->f18;
    P[0x2c / 4] = a3;
    P[0x2c / 4] = a3;
    P[0x2c / 4] = 0x1000;
    func_0204cdf4(o, cnt, buf, flag);
    *(vu32 *)0x4000448 = 1;
}
