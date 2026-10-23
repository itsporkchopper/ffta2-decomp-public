#include "types.h"

typedef struct O {
    u8 pad0[0x8c];
    u8 *f8c;
    u8 pad90[6];
    s16 f96;
    u8 pad98[4];
    s16 f9c;
    s16 f9e;
    s16 fa0;
    s16 fa2;
    s16 fa4;
    s16 fa6;
    s16 fa8;
    s16 faa;
    u8 padac[8];
    u16 hb4;
    u16 hb6;
    u8 padb8[6];
    u8 fbe;
    u8 fbf;
    u8 padc0[4];
    s32 c0 : 2;
    s32 c2 : 2;
    s32 c4 : 3;
    s32 b7 : 1;
    u32 b8 : 1;
    s32 b9 : 1;
    s32 b10 : 1;
    s32 b11 : 1;
} O;

extern u32 func_020b3968(O *o);
extern u32 func_020b397c(O *o);
extern s32 func_020ca3f8(u8 *a, u8 *b);
extern s32 func_020ca7b4(u8 *p, s32 x, s32 y, s32 k);
extern s32 func_020ca85c(u8 *p, s32 x, s32 y, s32 k);
extern s32 func_020ca90c(u8 *p, s32 x, s32 y);
extern s32 func_020e0cc0(void);
extern s32 func_020b3ce8(O *o);
extern s32 func_020b3a44(O *o, s32 a, s32 b);
extern s32 func_020b39dc(O *o, s32 a, s32 b);
extern s32 func_020b3c50(O *o, s32 r);
extern s32 _s32_div_f(s32 a, s32 b);

#pragma opt_propagation off
s32 func_020b3cf8(O *o, u16 *p9, u16 k8, s32 flag, u16 k5)
{
    u8 pr[2];
    s32 v7 = (s16)func_020b3968(o);
    s32 v4 = (s16)func_020b397c(o);
    s32 r5;
    s32 r6;
    s32 s10;
    s32 old20;
    s32 old1c;
    s32 old18;
    s32 old14;
    s32 n;
    s32 lim;
    s32 t;
    s32 s;

    if (v7 > o->f9c) {
        v7 = o->f9c;
    }
    if (v4 > o->f9e) {
        v4 = o->f9e;
    }
    r5 = 0;
    old20 = o->fa4;
    old1c = o->fa2;
    old18 = o->fa6;
    old14 = o->fa8;
    if (flag != 0) goto L41c0;
    if (o->f8c == 0) goto L41c0;
    if (func_020ca3f8(&pr[1], &pr[0]) == 0) goto L41c0;
    if ((k5 & 5) == 0) goto L3f0c;
    r6 = func_020ca7b4(o->f8c, pr[1], pr[0], 1);
    s10 = func_020ca7b4(o->f8c, pr[1], pr[0], 6);
    if (r6 != -1) {
        o->b11 = 0;
    }
    if ((k5 & 4) != 0) {
        o->b8 = 0;
        o->c2 = 0;
        if (r6 != -1 || s10 != -1 || func_020ca90c(o->f8c, pr[1], pr[0]) != 0) {
            o->b11 = 0;
        } else {
            o->b11 = 1;
        }
    }
    if (r6 == -1) goto L3fc4;
    n = func_020b3ce8(o);
    if (o == 0) {
        t = 0;
    } else {
        t = o->fa8 + o->fa2 + o->f9e * (o->fa6 + o->fa4);
    }
    if (n + r6 != t) {
        r5 = 1;
        if (func_020b3a44(o, n, n + r6) != 0) {
            func_020b39dc(o, 0, 0);
        }
    }
    if (o->fa4 == old20 && o->fa6 == old18 && o->fa2 == old1c && o->fa8 == old14) {
        r5 = 0;
    }
    if (r5 != 0) {
        o->b8 = 1;
        return r5;
    }
    goto L3fc4;
L3f0c:
    if ((k5 & 2) == 0) goto L3fc4;
    t = func_020ca7b4(o->f8c, pr[1], pr[0], 1);
    if (t != -1) {
        if (o->b9 == 0) {
            *p9 = o->hb4;
        }
    } else {
        if (o->b11 != 0 && o->b10 != 0) {
            *p9 = o->hb6;
        } else if (o->fbf != 0) {
            if (func_020e0cc0() == 3) {
                *p9 = o->hb6;
            }
        } else if (o->fbe != 0) {
            if (func_020e0cc0() == 3) {
                *p9 = o->hb4;
            }
        }
    }
    o->c2 = 0;
    o->b8 = 0;
    return 0;
L3fc4:
    if (o->b7 == 0 || o->faa == 0) goto L41c0;
    if ((k5 & 0xc) == 0) goto L41c0;
    if (func_020ca3f8(&pr[1], &pr[0]) == 0) goto L41c0;
    r6 = func_020ca85c(o->f8c, pr[1], pr[0], 2);
    s10 = func_020ca7b4(o->f8c, pr[1], pr[0], 2);
    if (r6 != -1) {
        o->b11 = 0;
    }
    if (o->faa != 0 && r6 == 0) {
        s32 s4 = o->f9c;
        s32 sc = o->f96 * v7 - 0x18;
        s32 s8 = v7 * sc / s4;
        s32 q;
        s32 a1;
        s32 hh;
        s32 ip;
        s32 a0;
        if (o == 0) {
            n = 0;
        } else {
            n = o->fa8 + o->fa2 + o->f9e * o->fa6;
        }
        q = _s32_div_f(n, o->f9e);
        if (q >= s4 - v7) {
            q = sc - s8;
        } else {
            q = _s32_div_f(q * sc, s4);
        }
        a1 = (u16)q;
        hh = s8 / 2;
        ip = *(s32 *)(o->f8c + 4 + s10 * 0x14);
        a1 = a1 + hh;
        a0 = a1 + hh;
        s = pr[0] - ip;
        if (s > a0) {
            if ((o->c2 & 2) == 0) {
                flag = 0x400;
                r6 = 2;
            }
        } else if (s < a1 - hh) {
            if ((o->c2 & 1) == 0) {
                flag = 0x400;
                r6 = 1;
            }
        }
    }
    if ((k5 & 8) != 0) {
        if (r6 == 1) {
            k8 = (u16)(k8 | 0x40);
        } else if (r6 == 2) {
            k8 = (u16)(k8 | 0x80);
        }
    }
    if ((k5 & 4) != 0) {
        if (r6 == 1) {
            *p9 = *p9 | 0x40;
        } else if (r6 == 2) {
            *p9 = *p9 | 0x80;
        }
    }
L41c0:
    if (o->fa0 <= 1) return r5;
    if (o->f9c <= 1) goto L4520;
    if ((flag & 0x400) != 0 && o->faa != 0) {
        if ((k8 & 0x40) != 0) {
            if (o->fa6 > 0) {
                o->fa6 = o->fa6 - v7;
                r5 = 1;
                if (o->fa6 < 0) {
                    o->fa6 = 0;
                }
            } else if (o->fa4 > 0) {
                o->fa4 = 0;
                r5 = 1;
            } else if ((*p9 & 0x40) != 0) {
                o->fa6 = o->f9c - v7;
                o->fa4 = v7 - 1;
                r5 = 1;
            }
            r5 = func_020b3c50(o, r5);
        } else if ((k8 & 0x80) != 0) {
            t = 1;
            if (v4 > 1) {
                o->fa4 = o->fa4 + 1;
                if (o == 0) {
                    n = 0;
                } else {
                    n = o->fa8 + o->fa2 + o->f9e * (o->fa6 + o->fa4);
                }
                if (o != 0) {
                    lim = o->fa0;
                } else {
                    lim = 0;
                }
                if (n > lim - 1) {
                    t = 0;
                }
                o->fa4 = o->fa4 - 1;
            }
            s = o->fa6 + v7;
            if (o->f9c > s) {
                o->fa6 = s;
                r5 = 1;
                if (o->fa6 + v7 > o->f9c) {
                    o->fa6 = o->f9c - v7;
                }
            } else {
                if (t != 0 && v7 - 1 > o->fa4) {
                    o->fa4 = v7 - 1;
                    r5 = 1;
                } else if ((*p9 & 0x80) != 0) {
                    o->fa4 = 0;
                    o->fa6 = 0;
                    r5 = 1;
                }
            }
            r5 = func_020b3c50(o, r5);
        }
        if (o->fa4 == old20 && o->fa6 == old18) {
            r5 = 0;
        }
        if (r5 != 0) {
            o->b8 = 1;
            return r5;
        }
        goto L4540;
    } else {
        if ((k8 & 0x40) != 0) {
            if (o->fa4 > 0) {
                o->fa4 = o->fa4 - 1;
                r5 = 1;
            } else if (o->fa6 > 0) {
                o->fa6 = o->fa6 - 1;
                r5 = 1;
            } else if ((*p9 & 0x40) != 0) {
                o->fa6 = o->f9c - v7;
                o->fa4 = v7 - 1;
                r5 = 1;
            }
            r5 = func_020b3c50(o, r5);
        } else if ((k8 & 0x80) != 0) {
            t = 1;
            if (v4 > 1) {
                o->fa4 = o->fa4 + 1;
                if (o == 0) {
                    n = 0;
                } else {
                    n = o->fa8 + o->fa2 + o->f9e * (o->fa6 + o->fa4);
                }
                if (o != 0) {
                    lim = o->fa0;
                } else {
                    lim = 0;
                }
                if (n > lim - 1) {
                    t = 0;
                }
                o->fa4 = o->fa4 - 1;
            }
            if (t != 0 && v7 - 1 > o->fa4) {
                o->fa4 = o->fa4 + 1;
                r5 = 1;
            } else if (o->f9c - v7 > o->fa6) {
                o->fa6 = o->fa6 + 1;
                r5 = 1;
            } else if ((*p9 & 0x80) != 0) {
                o->fa4 = 0;
                o->fa6 = 0;
                r5 = 1;
            }
            r5 = func_020b3c50(o, r5);
        }
        if (o->fa4 == old20 && o->fa6 == old18) {
            r5 = 0;
        }
    }
L4520:
    if (r5 != 0) {
        o->b8 = 1;
        return r5;
    }
L4540:
    s = o->f9e;
    if (s <= 1) goto L4710;
    if ((k8 & 0x20) != 0) {
        if (o->fa2 > 0) {
            o->fa2 = o->fa2 - 1;
            r5 = 1;
        } else if (o->fa8 > 0) {
            o->fa8 = o->fa8 - 1;
            r5 = 1;
        } else if ((*p9 & 0x20) != 0) {
            o->fa8 = s - v4;
            o->fa2 = v4 - 1;
            r5 = 1;
        }
        goto lcond;
lbody:
        if (o->fa2 > 0) {
            o->fa2 = o->fa2 - 1;
            r5 = 1;
        } else if (o->fa8 > 0) {
            o->fa8 = o->fa8 - 1;
            r5 = 1;
        } else {
            goto L46f4;
        }
lcond:
        if (o == 0) {
            n = 0;
        } else {
            n = o->fa8 + o->fa2 + o->f9e * (o->fa6 + o->fa4);
        }
        if (o != 0) {
            lim = o->fa0;
        } else {
            lim = 0;
        }
        if (n > lim - 1) goto lbody;
        goto L46f4;
    } else if ((k8 & 0x10) != 0) {
        if (v4 - 1 > o->fa2) {
            o->fa2 = o->fa2 + 1;
            r5 = 1;
        } else if (s - v4 > o->fa8) {
            o->fa8 = o->fa8 + 1;
            r5 = 1;
        } else if ((*p9 & 0x10) != 0) {
            o->fa2 = 0;
            o->fa8 = 0;
            r5 = 1;
        }
        if (o == 0) {
            n = 0;
        } else {
            n = o->fa8 + o->fa2 + o->f9e * (o->fa6 + o->fa4);
        }
        if (o != 0) {
            lim = o->fa0;
        } else {
            lim = 0;
        }
        if (n > lim - 1) {
            o->fa8 = 0;
            o->fa2 = 0;
            r5 = 1;
        }
    }
L46f4:
    if (o->fa2 == old1c && o->fa8 == old14) {
        r5 = 0;
    }
L4710:
    if (r5 != 0) {
        o->b8 = 1;
    }
    return r5;
}
