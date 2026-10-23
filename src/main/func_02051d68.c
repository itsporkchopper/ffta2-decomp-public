#include "types.h"
#pragma opt_lifetimes off

typedef u32 (*Fn)(void);
typedef struct {
    u8 pad0[0x19c];
    u8 *f19c;
    u32 pad1a0;
    s32 f1a4;
    u8 pad1a8[0x270 - 0x1a8];
    u32 w0 : 4;
    u32 b4 : 1;
    u32 w5 : 4;
    u32 b9 : 1;
    u32 b10 : 1;
    u8 pad274[0x688 - 0x274];
    s32 f688;
    u8 b68c;
    u8 b68d;
    u8 b68e;
    u8 b68f;
    s32 f690;
    u8 pad694[4];
    u8 b698;
    u8 b699;
    u8 pad69a[0x79c - 0x69a];
    u8 a79c[0x84];
    Fn f820;
    Fn f824;
    Fn f828;
    u16 h82c;
    u16 h82e;
    u16 h830;
    u8 pad832[0x900 - 0x832];
    s16 h900;
    s16 h902;
    u8 b904[2];
    u8 b906;
    u8 b907;
} S;

extern u32 func_020ca450(void);
extern s32 func_020ca3f8(u8 *, u8 *);
extern s32 func_020ca7b4(u8 *, u32, u32, u32);
extern s32 func_020ca90c(u8 *, u32, u32);
extern s32 func_020ca85c(u8 *, u32, u32, u32);
extern void func_020a2ae8(u32);
extern void func_02051d2c(S *, s32);
extern void func_02051684(S *);
extern s32 _s32_div_f(s32, s32);

void func_02051d68(S *s0)
{
    /* decls */
    u8 pr[2];
    s32 c;
    u8 *h;
    s32 v4;
    s32 r7;
    s32 r8;
    u32 r9;
    u32 r5;
    u32 r11;
    s16 r1;
    s32 r4;
    s32 v8;
    u32 r6;
    s32 r0;
    S *s = s0;

    /* enddecls */
    s->f1a4 = 3;
    switch (s->f690) {
    case 0:
        goto top;
    case 1:
        goto c1;
    case 2:
        goto c2;
    default:
        return;
    }
top:
    if (s->b4 == 0) return;
    r5 = s->f824();
    r9 = func_020ca450();
    if (s->f19c != 0) {
        if (func_020ca3f8(&pr[1], &pr[0]) != 0) {
            if (r9 & 5) {
                r4 = func_020ca7b4(s->f19c, pr[1], pr[0], 1);
                c = func_020ca7b4(s->f19c, pr[1], pr[0], 2);
                if (r4 != -1) {
                    s->h900 = r4;
                    s->b906 = 0;
                }
                if (r9 & 4) {
                    if (r4 != -1) goto z;
                    if (c != -1) goto z;
                    if (func_020ca90c(s->f19c, pr[1], pr[0]) == 0) {
                        s->b906 = 1;
                        goto zz;
                    }
                z:
                    s->b906 = 0;
                zz:;
                }
                if (s->b68f != s->h900) {
                    if (s->b68f > s->h900) s->f1a4 = 0xa;
                    else s->f1a4 = 0xb;
                    s->h902 = -1;
                    r5 = 0;
                    func_020a2ae8(8);
                }
            } else if (r9 & 2) {
                r0 = func_020ca7b4(s->f19c, pr[1], pr[0], 1);
                if (r0 == -1) {
                    if (s->b906 != 0) {
                        if (s->b907 == 0) {
                            r5 = s->h82e & 2;
                        }
                    }
                } else if (r0 == s->h902) {
                    r5 = s->h82c;
                } else {
                    s->h900 = r0;
                    r5 = 0;
                    s->h902 = s->h900;
                }
            }
            s->b68e = s->h900 + (s->b68e - s->b68f);
            s->b68f = s->h900;
        }
    }
    if (r5 & s->h82c) {
        s->h830 = r5;
        if (s->a79c[s->b68e] & 1) {
            s->f1a4 = 8;
            if (s->b9) return;
            func_020a2ae8(0xa);
            return;
        } else {
            s->f1a4 = 7;
            if (s->b9) return;
            func_020a2ae8(1);
            return;
        }
    }
    if (r5 & s->h82e) {
        s->h830 = r5;
        s->f1a4 = 9;
        if (s->b10) return;
        func_020a2ae8(4);
        return;
    }
    r6 = s->f828();
    if (s->f820 != 0) {
        r11 = s->f820();
        if (s->b698 != 0 && (r9 & 0xc) && func_020ca3f8(&pr[1], &pr[0]) != 0) {
            h = s->f19c;
            r4 = func_020ca85c(h, pr[1], pr[0], 2);
            c = func_020ca7b4(h, pr[1], pr[0], 6);
            if (r4 != -1) s->b906 = 0;
            if (s->b698 != 0 && r4 == 0) {
                r7 = s->b68d;
                r8 = s->b68c;
                v8 = s->b699 - 0x18;
                v4 = (r7 * v8) / r8;
                r1 = s->b68e - s->b68f;
                if (r1 >= r8 - r7) {
                    r0 = v8 - v4;
                } else {
                    r0 = (r1 * v8) / r8;
                }
                {
                    u16 t = r0;
                    s32 half = v4 / 2;
                    s32 d = pr[0] - *(s32 *)(h + 4 + c * 0x14);
                    if (d > t + half + half) {
                        r11 = 0x400;
                        r4 = 2;
                    } else if (d < t + half - half) {
                        r11 = 0x400;
                        r4 = 1;
                    }
                }
            }
            if (r9 & 8) {
                if (r4 == 1) r6 = (u16)(r6 | 0x40);
                else if (r4 == 2) r6 = (u16)(r6 | 0x80);
            }
            if (r9 & 4) {
                if (r4 == 1) r5 = (u16)(r5 | 0x40);
                else if (r4 == 2) r5 = (u16)(r5 | 0x80);
            }
        }
    } else {
        r11 = 0;
    }
    if ((r11 & 0x400) && s->b698 != 0) {
        u8 b7 = s->b68f;
        s32 b1 = s->b68e;
        u8 d3;
        r0 = 0;
        d3 = b1 - b7;
        if (r6 & 0x40) {
            if (d3 != 0) {
                if (d3 >= s->b68d) s->b68e = b1 - s->b68d;
                else s->b68e = b7;
                r0 = 2;
            } else if (b1 != 0) {
                s->b68e = 0;
                s->b68f = 0;
                r0 = 1;
            } else if (r5 & 0x40) {
                r0 = 2;
                s->b68e = s->b68c - 1;
                s->b68f = s->b68d - 1;
                r1 = b1 + (s->b68d - 1);
            }
            if (r0 != 0) s->f1a4 = 0xa;
        } else if (r6 & 0x80) {
            s32 t4 = s->b68d;
            s32 t2 = s->b68c;
            s32 t3 = d3 + t4;
            if (t3 < t2) {
                if (t3 <= t2 - t4) r0 = b1 + t4;
                else r0 = b7 + (t2 - t4);
                s->b68e = r0;
                r0 = 2;
            } else if (b1 != t2 - 1) {
                s->b68e = t2 - 1;
                s->b68f = s->b68d - 1;
                r0 = 1;
            } else if (r5 & 0x80) {
                s->b68e = r0;
                r1 = b1 - (s->b68d - 1);
                s->b68f = r0;
                r0 = 2;
            }
            if (r0 != 0) s->f1a4 = 0xb;
        }
        if (r0 == 0) return;
        if ((u32)r0 > 1) {
            func_02051d2c(s, (s16)((r1 - s->b68e) << 4));
            func_02051684(s);
        }
        s->h900 = s->b68f;
        s->h902 = s->h900;
        func_020a2ae8(8);
        return;
    }
    if (r6 & 0x40) {
        if (s->b68e != 0) {
            s->b68e = s->b68e - 1;
            func_020a2ae8(8);
            if (s->b68f != 0) {
                s->b68f = s->b68f - 1;
            } else {
                s->f688 = 0x10;
                s->f690 = 2;
                func_02051684(s);
            }
            s->h900 = s->b68f;
            s->h902 = s->h900;
            s->f1a4 = 0xa;
            return;
        }
        if ((r5 & 0x40) == 0) return;
        s->b68e = s->b68c - 1;
        func_020a2ae8(8);
        if (s->b68d < s->b68c) s->b68f = s->b68d - 1;
        else s->b68f = s->b68c - 1;
        if (s->b698 != 0) {
            func_02051d2c(s, (s16)(-((s->b68c - s->b68d) << 4)));
        }
        func_02051684(s);
        s->h900 = s->b68f;
        s->h902 = s->h900;
        s->f1a4 = 0xa;
        return;
    }
    if (r6 & 0x80) {
        if (s->b68e < s->b68c - 1) {
            s->b68e = s->b68e + 1;
            func_020a2ae8(8);
            if (s->b68f < s->b68d - 1) {
                s->b68f = s->b68f + 1;
            } else {
                s->f688 = 0x10;
                s->f690 = 1;
                func_02051684(s);
            }
            s->h900 = s->b68f;
            s->h902 = s->h900;
            s->f1a4 = 0xb;
            return;
        }
        if ((r5 & 0x80) == 0) return;
        s->b68e = 0;
        func_020a2ae8(8);
        s->b68f = 0;
        if (s->b698 != 0) {
            func_02051d2c(s, (s16)((s->b68c - s->b68d) << 4));
        }
        func_02051684(s);
        s->h900 = s->b68f;
        s->h902 = s->h900;
        s->f1a4 = 0xb;
        return;
    }
    if (r6 & 0x20) {
        s->f1a4 = 0xc;
        return;
    }
    if (r6 & 0x10) s->f1a4 = 0xd;
    return;
c1:
    func_02051d2c(s, -4);
    s->f688 = s->f688 - 4;
    if (s->f688 > 0) return;
    s->f690 = 0;
    goto top;
c2:
    func_02051d2c(s, 4);
    s->f688 = s->f688 - 4;
    if (s->f688 <= 0) {
        s->f690 = 0;
        goto top;
    }
}
