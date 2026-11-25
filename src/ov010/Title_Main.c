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

extern G *gTitle;


extern void Title_Initialize(A *a);
extern void NNS_SndSetMasterVolume(u32);
extern void GXx_SetMasterBrightness_(u32, u32);
extern void func_0201ddf0(A *a, void *f);
extern void func_021129a4(void);
extern void func_0208a55c(u32, u32, u32);
extern s32 func_0208a5bc(void);
extern s32 func_0201e4f8(void);
extern void func_0210dd04(A *a, u32 b);
extern s32 func_02112988(void);
extern s32 Title_StartEffectSequenceAndWait(A *a, u32 b, u32 c, s32 d);
extern void Efx_RequestHandleRelease(s32);
extern void SndPlayer_FadeVolume(void *, u32, u32);
extern void SndPlayer_Start(void *, u32);
extern void UiObj_SetVisible(void *, u32);
extern void HitRects_Unregister(u32);
extern u32 Pad_GetPressed(void);
extern u32 Touch_GetFlags(void);
extern void HitRects_Register(void *);
extern s32 Touch_GetPos(u8 *, u8 *);
extern s32 HitRects_FindAt(void *, u32, u32, u32);
extern void Sound_PlayMenuEffect(u32);
extern void Sound_PlayMenuExtEffect(u32);
extern void Pad_ClearPressed(void);
extern s32 Title_GetLanguageChoiceIndex(void);
extern void SndPlayer_Stop(void *);
extern void Title_ApplyLanguageChoice(u32);
extern void func_0201f698(u32);
extern void func_02113fac(void);
extern void func_02113fc0(void);
extern s32 func_0210cf9c(u16 *);
extern u32 Language_GetResourceIndex(void);
extern s32 func_0210d16c(u32, u16 *, u8 *, u32, u32);
extern void OS_ReleaseLockID(u32);
extern void func_021129b8(s32);
extern void func_0201e698(A *a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g);
extern s32 func_0201e554(A *a, u32 b, u32 c, u32 d, u32 e, u32 f);
extern s32 Title_CheckLinkedSavePayloads(A *a, u16 *b);
extern void func_0210da34(u16 *);
extern void func_02112c40(A *a, u32 b);
extern void Title_Shutdown(A *a);
extern void Title_AdvanceTimeoutCounter(void);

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

    Title_Initialize(a);
    NNS_SndSetMasterVolume(0x7f);
    GXx_SetMasterBrightness_(0x400006c, 0);
    func_0201ddf0(a, Title_AdvanceTimeoutCounter);
    sel = gTitle->wec;
    r6 = gTitle->wf0;
    r7 = gTitle->wf4;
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
            Efx_RequestHandleRelease(Title_StartEffectSequenceAndWait(a, 2, 1, 0));
            a->cb(8);
            Efx_RequestHandleRelease(Title_StartEffectSequenceAndWait(a, 4, 1, 0));
            a->cb(8);
            func_021129a4();
        }
        gTitle->w140 = 0;
        SndPlayer_FadeVolume(gTitle->w10c, 1, 0x64);
        SndPlayer_Start(gTitle->w10c, 0);
        Efx_RequestHandleRelease(Title_StartEffectSequenceAndWait(a, 3, 1, 0));
        gTitle->w104 = 0;
        gTitle->w108 = 0;
        UiObj_SetVisible(gTitle->w1c, 1);
        func_0208a55c(0x10, 0x1e, 0);
        i = 0;
        one = 1;
        goto l1c;
l1b:
        gTitle->w104 = i;
        a->cb(one);
        i++;
l1c:
        if (i <= 0x1f) goto l1b;
        handle = Title_StartEffectSequenceAndWait(a, 1, 1, 0x63);
        UiObj_SetVisible(gTitle->w20, 1);
        UiObj_SetVisible(gTitle->w24, 1);
        i = 0;
        one = 1;
        goto l2c;
l2b:
        gTitle->w108 = i;
        a->cb(one);
        i++;
l2c:
        if (i <= 0x1f) goto l2b;
        cnt = 0;
        HitRects_Unregister(0);
        for (;;) {
            keys = Pad_GetPressed();
            w.t = Touch_GetFlags();
            obj = gTitle->w20;
            HitRects_Register((u8 *)obj + 0x7c);
            if (w.t != 0 && Touch_GetPos(&w.cx, &w.cy) != 0) {
                if (w.t & 1) {
                    r = HitRects_FindAt((u8 *)obj + 0x7c, w.cx, w.cy, 1);
                    cnt = 0;
                    if (r != -1) {
                        sel = r;
                    }
                    if (gTitle->wec != sel) {
                        psel = -1;
                        keys = 0;
                        Sound_PlayMenuEffect(8);
                    }
                } else if (w.t & 2) {
                    r = HitRects_FindAt((u8 *)obj + 0x7c, w.cx, w.cy, 1);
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
                Sound_PlayMenuEffect(8);
            } else if (keys & 0x80) {
                sel++;
                if (sel > 4) {
                    sel = 0;
                }
                cnt = 0;
                Sound_PlayMenuEffect(8);
            }
            gTitle->wec = sel;
            flag = 0;
            if (sel == 1 && gTitle->wfc == 0) {
                flag = 1;
            }
            if (sel == 2 && gTitle->wf8 == 0) {
                flag = 1;
            }
            if (sel == 3 && gTitle->w100 == 0) {
                flag = 1;
            }
            if (keys & 1) {
                if (flag == 0) {
                    HitRects_Unregister(0);
                    if (sel == 0) {
                        obj = gTitle->w28;
                        HitRects_Register((u8 *)obj + 0x7c);
                        Sound_PlayMenuEffect(1);
                        UiObj_SetVisible(gTitle->w20, 0);
                        UiObj_SetVisible(gTitle->w28, 1);
                        Pad_ClearPressed();
                        a->cb(1);
                        for (;;) {
                            keys = Pad_GetPressed();
                            ta = Touch_GetFlags();
                            if (ta != 0 && Touch_GetPos(&w.cx, &w.cy) != 0) {
                                if (ta & 5) {
                                    r = HitRects_FindAt((u8 *)obj + 0x7c, w.cx, w.cy, 1);
                                    cnt = 0;
                                    if (r != -1) {
                                        r6 = r;
                                        r8 = cnt;
                                    }
                                    if (ta & 4) {
                                        if (r != -1) r8 = 0; else r8 = 1;
                                    }
                                    if (gTitle->wf0 != r6) {
                                        p1 = -1;
                                        keys = 0;
                                        Sound_PlayMenuEffect(8);
                                    }
                                } else if (ta & 2) {
                                    r = HitRects_FindAt((u8 *)obj + 0x7c, w.cx, w.cy, 1);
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
                                Sound_PlayMenuEffect(8);
                                p1 = r6;
                            } else if (keys & 0x80) {
                                r6++;
                                if (r6 > 1) {
                                    r6 = 0;
                                }
                                cnt = 0;
                                Sound_PlayMenuEffect(8);
                                p1 = r6;
                            }
                            gTitle->wf0 = r6;
                            if (keys & 2) {
                                HitRects_Unregister(0);
                                r6 = 0;
                                p1 = 0;
                                Sound_PlayMenuEffect(4);
                                UiObj_SetVisible(gTitle->w28, r6);
                                UiObj_SetVisible(gTitle->w20, 1);
                                cnt = r6;
                                break;
                            } else if (keys & 1) {
                                done = 1;
                                Sound_PlayMenuExtEffect(0xe);
                                break;
                            } else {
                                cnt++;
                                if (gTitle->w140 < 0x1824 || cnt <= 0x1e) {
                                    a->cb(1);
                                    continue;
                                }
                                break;
                            }
                        }
                    } else if (sel == 4) {
                        obj = gTitle->w2c;
                        HitRects_Register((u8 *)obj + 0x7c);
                        Sound_PlayMenuEffect(1);
                        UiObj_SetVisible(gTitle->w20, 0);
                        UiObj_SetVisible(gTitle->w2c, 1);
                        Pad_ClearPressed();
                        a->cb(1);
                        for (;;) {
                            keys = Pad_GetPressed();
                            tb = Touch_GetFlags();
                            if (tb != 0 && Touch_GetPos(&w.cx, &w.cy) != 0) {
                                if (tb & 5) {
                                    r = HitRects_FindAt((u8 *)obj + 0x7c, w.cx, w.cy, 1);
                                    cnt = 0;
                                    if (r != -1) {
                                        r7 = r;
                                        r8 = cnt;
                                    }
                                    if (tb & 4) {
                                        if (r != -1) r8 = 0; else r8 = 1;
                                    }
                                    if (gTitle->wf4 != r7) {
                                        p2 = -1;
                                        keys = 0;
                                        Sound_PlayMenuEffect(8);
                                    }
                                } else if (tb & 2) {
                                    r = HitRects_FindAt((u8 *)obj + 0x7c, w.cx, w.cy, 1);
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
                                Sound_PlayMenuEffect(8);
                            } else if (keys & 0x80) {
                                r7++;
                                if (r7 > 2) {
                                    r7 = 0;
                                }
                                cnt = 0;
                                p2 = r7;
                                Sound_PlayMenuEffect(8);
                            }
                            gTitle->wf4 = r7;
                            if (keys & 2) {
                                HitRects_Unregister(0);
                                r7 = Title_GetLanguageChoiceIndex();
                                p2 = r7;
                                Sound_PlayMenuEffect(4);
                                UiObj_SetVisible(gTitle->w2c, 0);
                                UiObj_SetVisible(gTitle->w20, 1);
                                cnt = 0;
                                break;
                            } else if (keys & 1) {
                                done = 1;
                                Sound_PlayMenuEffect(1);
                                break;
                            } else {
                                cnt++;
                                if (gTitle->w140 < 0x1824 || cnt <= 0x1e) {
                                    a->cb(1);
                                    continue;
                                }
                                break;
                            }
                        }
                    } else {
                        done = 1;
                        Sound_PlayMenuEffect(1);
                        goto fin;
                    }
                } else {
                    Sound_PlayMenuEffect(0xa);
                }
            }
            if (done != 0) {
                break;
            }
            cnt++;
            if (gTitle->w140 < 0x1824 || cnt <= 0x1e) {
                a->cb(1);
                continue;
            }
            break;
        }
fin:
        HitRects_Unregister(0);
        SndPlayer_FadeVolume(gTitle->w10c, 0x1e, 0);
        func_0208a55c(1, 0x1e, 0);
        one = 1;
        for (;;) {
            if (func_0208a5bc() != 0) break;
            a->cb(one);
        }
        Efx_RequestHandleRelease(handle);
        SndPlayer_Stop(gTitle->w10c);
        UiObj_SetVisible(gTitle->w1c, 0);
        UiObj_SetVisible(gTitle->w20, 0);
        UiObj_SetVisible(gTitle->w24, 0);
        UiObj_SetVisible(gTitle->w28, 0);
        UiObj_SetVisible(gTitle->w2c, 0);
        a->cb(1);
        if (done == 0) {
            sel = 6;
            done = 1;
            gTitle->wec = sel;
        }
        if (done != 0) {
            if (sel == 4) {
                Title_ApplyLanguageChoice(gTitle->wf4);
                func_0201f698(1);
                func_02113fac();
                r = func_0210cf9c(&w.buf36);
                if (r >= 0) {
                    w.key[0] = 0x4c;
                    w.key[1] = 0x41;
                    w.key[2] = 0x4e;
                    w.key[3] = 0x47;
                    w.key[4] = Language_GetResourceIndex();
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
                func_021129b8(gTitle->wf0);
                if (gTitle->wf0 == 1) {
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
                Sound_PlayMenuEffect(0xb);
                if (func_0201e554(a, 0xcb90, 0x20, 0, 0, 1) != 0) {
                    done = 0;
                }
                if (Title_CheckLinkedSavePayloads(a, &w.buf38) != 0) {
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
    Title_Shutdown(a);
    return sel;
}
