#pragma opt_lifetimes off
#include "types.h"

typedef struct {
    u8 p0[0x1c];
    void *w1c;
    void *w20;
    void *w24;
    void *w28;
    void *w2c;
    u8 p30[0xec - 0x30];
    s32 wec;
    s32 wf0;
    s32 wf4;
    s32 wf8;
    s32 wfc;
    s32 w100;
    s32 w104;
    s32 w108;
    void *w10c;
    u8 p110[0x140 - 0x110];
    s32 w140;
} G;

typedef struct {
    u32 pad[3];
    void (*cb)(int);
} A;

extern G *data_ov010_021357a0;


extern void func_ov010_0213400c(A *a);
extern void func_0201b2b4(u32);
extern void func_02003608(u32, u32);
extern void func_0201ddf0(A *a, void *f);
extern void func_021129a4(void);
extern void func_0208a55c(u32, u32, u32);
extern s32 func_0208a5bc(void);
extern s32 func_0201e4f8(void);
extern void func_0210dd04(A *a, u32 b);
extern s32 func_02112988(void);
extern s32 func_ov010_02134954(A *a, u32 b, u32 c, s32 d);
extern void func_02027e44(s32);
extern void func_02042534(void *, u32, u32);
extern void func_02042460(void *, u32);
extern void func_020b274c(void *, u32);
extern void func_020caa18(u32);
extern u32 Pad_GetPressed(void);
extern u32 func_020ca450(void);
extern void func_020ca9bc(void *);
extern s32 Touch_GetPos(u8 *, u8 *);
extern s32 func_020ca7b4(void *, u32, u32, u32);
extern void func_020a2ae8(u32);
extern void func_020a2b30(u32);
extern void Pad_ClearPressed(void);
extern s32 func_ov010_02133f7c(void);
extern void func_02042588(void *);
extern void func_ov010_02133fc8(u32);
extern void func_0201f698(u32);
extern void func_02113fac(void);
extern void func_02113fc0(void);
extern s32 func_0210cf9c(u16 *);
extern u32 func_0201d63c(void);
extern s32 func_0210d16c(u32, u16 *, u8 *, u32, u32);
extern void OS_ReleaseLockID(u32);
extern void func_021129b8(s32);
extern void func_0201e698(A *a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g);
extern s32 func_0201e554(A *a, u32 b, u32 c, u32 d, u32 e, u32 f);
extern s32 func_ov010_02133e1c(A *a, u16 *b);
extern void func_0210da34(u16 *);
extern void func_02112c40(A *a, u32 b);
extern void func_ov010_02134704(A *a);
extern void func_ov010_02134a18(void);

s32 Title_Main(A *a)
{
    struct { u32 t; u8 cy; u8 cx; u16 buf36; u16 buf38; u8 key[5]; } w;
    s32 psel;
    s32 sel;
    s32 p1;
    s32 p2;
    s32 done;
    s32 handle;
    u32 ta;
    u32 tb;
    void *obj;
    s32 r6;
    s32 r7;
    s32 r8;
    s32 cnt;
    u32 keys;
    s32 one;
    s32 i;
    s32 flag;
    s32 r;

    func_ov010_0213400c(a);
    func_0201b2b4(0x7f);
    func_02003608(0x400006c, 0);
    func_0201ddf0(a, func_ov010_02134a18);
    sel = data_ov010_021357a0->wec;
    r6 = data_ov010_021357a0->wf0;
    r7 = data_ov010_021357a0->wf4;
    psel = sel;
    p1 = r6;
    p2 = r7;
    done = 0;
    if (*(u32 *)0x027ffc20 != 0) {
        func_021129a4();
    }
    do {
        func_0208a55c(0x20, 0x1e, 0);
        one = 1;
        for (;;) {
            if (func_0208a5bc() != 0) break;
            a->cb(one);
        }
        r = func_0201e4f8();
        if (r != 0 && r != 2) {
            func_0210dd04(a, r == 0x400 ? 0x90a7 : 0x90ab);
        }
        if (func_02112988() != 0) {
            func_02027e44(func_ov010_02134954(a, 2, 1, 0));
            a->cb(8);
            func_02027e44(func_ov010_02134954(a, 4, 1, 0));
            a->cb(8);
            func_021129a4();
        }
        data_ov010_021357a0->w140 = 0;
        func_02042534(data_ov010_021357a0->w10c, 1, 0x64);
        func_02042460(data_ov010_021357a0->w10c, 0);
        func_02027e44(func_ov010_02134954(a, 3, 1, 0));
        data_ov010_021357a0->w104 = 0;
        data_ov010_021357a0->w108 = 0;
        func_020b274c(data_ov010_021357a0->w1c, 1);
        func_0208a55c(0x10, 0x1e, 0);
        i = 0;
        one = 1;
        goto l1c;
l1b:
        data_ov010_021357a0->w104 = i;
        a->cb(one);
        i++;
l1c:
        if (i <= 0x1f) goto l1b;
        handle = func_ov010_02134954(a, 1, 1, 0x63);
        func_020b274c(data_ov010_021357a0->w20, 1);
        func_020b274c(data_ov010_021357a0->w24, 1);
        i = 0;
        one = 1;
        goto l2c;
l2b:
        data_ov010_021357a0->w108 = i;
        a->cb(one);
        i++;
l2c:
        if (i <= 0x1f) goto l2b;
        cnt = 0;
        func_020caa18(0);
        for (;;) {
            keys = Pad_GetPressed();
            w.t = func_020ca450();
            obj = data_ov010_021357a0->w20;
            func_020ca9bc((u8 *)obj + 0x7c);
            if (w.t != 0 && Touch_GetPos(&w.cx, &w.cy) != 0) {
                if (w.t & 1) {
                    r = func_020ca7b4((u8 *)obj + 0x7c, w.cx, w.cy, 1);
                    cnt = 0;
                    if (r != -1) {
                        sel = r;
                    }
                    if (data_ov010_021357a0->wec != sel) {
                        psel = -1;
                        keys = 0;
                        func_020a2ae8(8);
                    }
                } else if (w.t & 2) {
                    r = func_020ca7b4((u8 *)obj + 0x7c, w.cx, w.cy, 1);
                    cnt = 0;
                    if (r != -1) {
                        if (r != psel) {
                            sel = r;
                            psel = r;
                            keys = cnt;
                            goto e0;
                        }
                        keys = 1;
                    }
e0:
                }
            }
            if (keys & 0x40) {
                cnt = 0;
                sel--;
                if (sel < 0) {
                    sel = 4;
                }
                func_020a2ae8(8);
            } else if (keys & 0x80) {
                sel++;
                if (sel > 4) {
                    sel = 0;
                }
                cnt = 0;
                func_020a2ae8(8);
            }
            data_ov010_021357a0->wec = sel;
            flag = 0;
            if (sel == 1 && data_ov010_021357a0->wfc == 0) {
                flag = 1;
            }
            if (sel == 2 && data_ov010_021357a0->wf8 == 0) {
                flag = 1;
            }
            if (sel == 3 && data_ov010_021357a0->w100 == 0) {
                flag = 1;
            }
            if (keys & 1) {
                if (flag == 0) {
                    func_020caa18(0);
                    if (sel == 0) {
                        obj = data_ov010_021357a0->w28;
                        func_020ca9bc((u8 *)obj + 0x7c);
                        func_020a2ae8(1);
                        func_020b274c(data_ov010_021357a0->w20, 0);
                        func_020b274c(data_ov010_021357a0->w28, 1);
                        Pad_ClearPressed();
                        a->cb(1);
                        for (;;) {
                            keys = Pad_GetPressed();
                            ta = func_020ca450();
                            if (ta != 0 && Touch_GetPos(&w.cx, &w.cy) != 0) {
                                if (ta & 5) {
                                    r = func_020ca7b4((u8 *)obj + 0x7c, w.cx, w.cy, 1);
                                    cnt = 0;
                                    if (r != -1) {
                                        r6 = r;
                                        r8 = cnt;
                                    }
                                    if (ta & 4) {
                                        if (r != -1) r8 = 0; else r8 = 1;
                                    }
                                    if (data_ov010_021357a0->wf0 != r6) {
                                        p1 = -1;
                                        keys = 0;
                                        func_020a2ae8(8);
                                    }
                                } else if (ta & 2) {
                                    r = func_020ca7b4((u8 *)obj + 0x7c, w.cx, w.cy, 1);
                                    cnt = 0;
                                    if (r == -1) {
                                        if (r8 != 0) {
                                            keys = 2;
                                        }
                                    } else {
                                        if (r != p1) {
                                            r6 = r;
                                            p1 = r;
                                            keys = cnt;
                                            goto ep1;
                                        }
                                        keys = 1;
                                    }
ep1:
                                }
                            }
                            if (keys & 0x40) {
                                r6--;
                                if (r6 < 0) {
                                    r6 = 1;
                                }
                                cnt = 0;
                                func_020a2ae8(8);
                                p1 = r6;
                            } else if (keys & 0x80) {
                                r6++;
                                if (r6 > 1) {
                                    r6 = 0;
                                }
                                cnt = 0;
                                func_020a2ae8(8);
                                p1 = r6;
                            }
                            data_ov010_021357a0->wf0 = r6;
                            if (keys & 2) {
                                func_020caa18(0);
                                r6 = 0;
                                p1 = 0;
                                func_020a2ae8(4);
                                func_020b274c(data_ov010_021357a0->w28, r6);
                                func_020b274c(data_ov010_021357a0->w20, 1);
                                cnt = r6;
                                break;
                            } else if (keys & 1) {
                                done = 1;
                                func_020a2b30(0xe);
                                break;
                            } else {
                                cnt++;
                                if (data_ov010_021357a0->w140 < 0x1824 || cnt <= 0x1e) {
                                    a->cb(1);
                                    continue;
                                }
                                break;
                            }
                        }
                    } else if (sel == 4) {
                        obj = data_ov010_021357a0->w2c;
                        func_020ca9bc((u8 *)obj + 0x7c);
                        func_020a2ae8(1);
                        func_020b274c(data_ov010_021357a0->w20, 0);
                        func_020b274c(data_ov010_021357a0->w2c, 1);
                        Pad_ClearPressed();
                        a->cb(1);
                        for (;;) {
                            keys = Pad_GetPressed();
                            tb = func_020ca450();
                            if (tb != 0 && Touch_GetPos(&w.cx, &w.cy) != 0) {
                                if (tb & 5) {
                                    r = func_020ca7b4((u8 *)obj + 0x7c, w.cx, w.cy, 1);
                                    cnt = 0;
                                    if (r != -1) {
                                        r7 = r;
                                        r8 = cnt;
                                    }
                                    if (tb & 4) {
                                        if (r != -1) r8 = 0; else r8 = 1;
                                    }
                                    if (data_ov010_021357a0->wf4 != r7) {
                                        p2 = -1;
                                        keys = 0;
                                        func_020a2ae8(8);
                                    }
                                } else if (tb & 2) {
                                    r = func_020ca7b4((u8 *)obj + 0x7c, w.cx, w.cy, 1);
                                    cnt = 0;
                                    if (r == -1) {
                                        if (r8 != 0) {
                                            keys = 2;
                                        }
                                    } else {
                                        if (r != p2) {
                                            r7 = r;
                                            p2 = r;
                                            keys = cnt;
                                            goto ep2;
                                        }
                                        keys = 1;
                                    }
ep2:
                                }
                            }
                            if (keys & 0x40) {
                                r7--;
                                if (r7 < 0) {
                                    r7 = 2;
                                }
                                cnt = 0;
                                p2 = r7;
                                func_020a2ae8(8);
                            } else if (keys & 0x80) {
                                r7++;
                                if (r7 > 2) {
                                    r7 = 0;
                                }
                                cnt = 0;
                                p2 = r7;
                                func_020a2ae8(8);
                            }
                            data_ov010_021357a0->wf4 = r7;
                            if (keys & 2) {
                                func_020caa18(0);
                                r7 = func_ov010_02133f7c();
                                p2 = r7;
                                func_020a2ae8(4);
                                func_020b274c(data_ov010_021357a0->w2c, 0);
                                func_020b274c(data_ov010_021357a0->w20, 1);
                                cnt = 0;
                                break;
                            } else if (keys & 1) {
                                done = 1;
                                func_020a2ae8(1);
                                break;
                            } else {
                                cnt++;
                                if (data_ov010_021357a0->w140 < 0x1824 || cnt <= 0x1e) {
                                    a->cb(1);
                                    continue;
                                }
                                break;
                            }
                        }
                    } else {
                        done = 1;
                        func_020a2ae8(1);
                        goto fin;
                    }
                } else {
                    func_020a2ae8(0xa);
                }
            }
            if (done != 0) {
                break;
            }
            cnt++;
            if (data_ov010_021357a0->w140 < 0x1824 || cnt <= 0x1e) {
                a->cb(1);
                continue;
            }
            break;
        }
fin:
        func_020caa18(0);
        func_02042534(data_ov010_021357a0->w10c, 0x1e, 0);
        func_0208a55c(1, 0x1e, 0);
        one = 1;
        for (;;) {
            if (func_0208a5bc() != 0) break;
            a->cb(one);
        }
        func_02027e44(handle);
        func_02042588(data_ov010_021357a0->w10c);
        func_020b274c(data_ov010_021357a0->w1c, 0);
        func_020b274c(data_ov010_021357a0->w20, 0);
        func_020b274c(data_ov010_021357a0->w24, 0);
        func_020b274c(data_ov010_021357a0->w28, 0);
        func_020b274c(data_ov010_021357a0->w2c, 0);
        a->cb(1);
        if (done == 0) {
            sel = 6;
            done = 1;
            data_ov010_021357a0->wec = sel;
        }
        if (done != 0) {
            if (sel == 4) {
                func_ov010_02133fc8(data_ov010_021357a0->wf4);
                func_0201f698(1);
                func_02113fac();
                r = func_0210cf9c(&w.buf36);
                if (r >= 0) {
                    w.key[0] = 0x4c;
                    w.key[1] = 0x41;
                    w.key[2] = 0x4e;
                    w.key[3] = 0x47;
                    w.key[4] = func_0201d63c();
                    r = func_0210d16c(0, &w.buf36, w.key, 5, r - 5);
                    OS_ReleaseLockID(w.buf36);
                    w.buf36 = 0;
                    if (r != 0) {
                        func_0208a55c(0x20, 0xf, 0);
                        one = 1;
                        for (;;) {
                            if (func_0208a5bc() != 0) break;
                            a->cb(one);
                        }
                        func_0210dd04(a, 0x90a7);
                    }
                } else {
                    func_0208a55c(0x20, 0xf, 0);
                    one = 1;
                    for (;;) {
                        if (func_0208a5bc() != 0) break;
                        a->cb(one);
                    }
                    func_0210dd04(a, 0x90ab);
                }
                func_02113fc0();
                func_0201f698(0);
            } else if (sel == 0) {
                func_021129b8(data_ov010_021357a0->wf0);
                if (data_ov010_021357a0->wf0 == 1) {
                    func_0208a55c(0x20, 0xf, 0);
                    one = 1;
                    for (;;) {
                        if (func_0208a5bc() != 0) break;
                        a->cb(one);
                    }
                    func_0201e698(a, 0xcba5, 0x20, 0, 0, 0, 0);
                    func_0208a55c(0x21, 0xf, 0);
                    one = 1;
                    for (;;) {
                        if (func_0208a5bc() != 0) break;
                        a->cb(one);
                    }
                }
            } else if (sel == 2) {
                func_0208a55c(0x20, 0xf, 0);
                one = 1;
                for (;;) {
                    if (func_0208a5bc() != 0) break;
                    a->cb(one);
                }
                func_020a2ae8(0xb);
                if (func_0201e554(a, 0xcb90, 0x20, 0, 0, 1) != 0) {
                    done = 0;
                }
                if (func_ov010_02133e1c(a, &w.buf38) != 0) {
                    func_0210dd04(a, 0x90ab);
                }
                func_0210da34(&w.buf38);
                func_0208a55c(0x21, 0xf, 0);
                one = 1;
                for (;;) {
                    if (func_0208a5bc() != 0) break;
                    a->cb(one);
                }
            }
        }
    } while (done == 0);
    func_0201ddf0(a, 0);
    if (sel == 0) {
        func_02112c40(a, 0x1e);
    }
    func_ov010_02134704(a);
    return sel;
}
