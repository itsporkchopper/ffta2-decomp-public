#include "types.h"
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_common_subs off
extern s32 UiTexture_FindByName(u32);
extern s32 func_020a3b14(u32);
extern s32 func_020a3f2c(u32);
extern void *func_020b4d38(void *);
extern u32 func_020b4de8(void *, u32, s32);
extern u32 func_020b4db4(void *, u32, s32);
extern void func_020b4d90(void *);
extern void MI_CpuFill8(void *, s32, s32);
extern s32 MsgGroup_GetLoadState(u32);
extern void Msg_LoadGroup(u32, u32, s32);
extern s32 SystemData_GetTable(u32);
extern void SystemData_LoadTable(u32, s32);
extern u32 Unit_ResolveSelector(u32);
extern u32 func_020a48b0(u32);
extern void func_02099e50(u32, u32);
extern u32 Language_GetResourceIndex(void);
extern u32 Language_GetResourceCode(void);
extern void OS_SPrintf(void *, u32, u32);
extern u32 FileEntry_Open(void *);
extern s32 FileEntry_GetSize(u32);
extern u32 Mem_AllocFromHeap(u32, s32, s32, s32);
extern void FileEntry_StartRead(u32, u32, s32);
extern u32 FileEntry_OpenPacked(u32, void *, u32, s32);
extern u32 EventAudio_LoadMidi(u32);
extern s32 Sound_HasCommonBank(u32);
extern void Sound_UnloadCommonBanks(u32);
extern void Sound_RequestCommonBanks(u32);
extern void ItemIcon_StartBankLoad(u32, u32);
extern s32 ItemIcon_GetPaletteData();
extern void ItemIcon_StartPaletteLoad(u32);
extern u32 func_0206d710(u32, u32, u32, u32);
extern u16 *UnitActor_GetRenderInstanceByUnit(u32);
extern void func_0206d758(u32, void *);
extern void func_020a3a70(void);
extern s32 func_020cbab8(void);
extern void func_020cb968(u32, u32);
extern s32 func_020e19a0(u32, void *, s32);
extern u32 func_020e502c(u32, void *);
extern void UiObj_SetRect(void *, s32, s32, u32, u32);
extern void UiObj_ShowTree(void *);
extern void func_020e3a78(void *);
extern void func_020e3eec(void *);
extern s32 func_020e3a70(void);
extern u32 data_021316c0[];
extern u32 data_021316b4[];
extern u32 data_0211e0f8[];
extern u8 data_0211e0f4[];
extern u32 data_0211b170[];

typedef struct { u8 type; u8 b1; u8 b2; u8 b3; u32 f4; } Ent;
typedef struct { u8 count; u8 pad[3]; Ent *ents; u32 f8; u32 fc; } Blk;
typedef struct { u8 type; u8 state; u8 b2; u8 g0 : 1; u8 g1 : 1; u8 g2 : 6; u32 f4; u32 f8; u32 fc; } E;
typedef struct { u8 a; u8 b; u8 c; u8 d; u32 f4; } S5;
typedef struct { u32 f0; u16 h4; u8 b6; u8 lo : 4; u8 hi : 4; } S12;
typedef struct {
    u8 pad0[0x7c]; u32 f7c; u32 pad80; u8 b84; u8 b85; u8 pad86[2]; u32 f88; u32 f8c; u32 f90; E e[1];
} O;

s32 func_020e40bc(O *op, u32 *mp) {
    O *o = op;
    u32 *m = mp;
    switch (m[0]) {
    case 1: {
        Blk *p = (Blk *)m[1];
        s32 i;
        s32 b;
        s32 a = 0;
        void *pool;
        u8 xbuf[0x40];
        u8 buf98[0x40];
        Ent *r6;
        u8 buf58[0x40];
        u8 buf18[0x40];
        u32 bufd8[20];
        o->b84 = a;
        o->f7c = p->f8;
        b = a;
        o->f88 = p->fc;
        *(u32 *)((u8 *)o + 0x80) = a;
        o->f8c = a;
        i = a;
        o->f90 = a;
        r6 = p->ents;
        goto cond1;
    body1:
        switch (r6->type) {
        case 0: case 1:
            goto found;
        case 2:
            switch (UiTexture_FindByName(r6->f4)) { case 0: goto found; }
            goto next1;
        case 15:
            if (func_020a3b14(r6->f4) != 0) {
            found:
                b = 1;
                goto after1;
            }
            break;
        default:
            break;
        }
    next1:
        i++;
        r6++;
    cond1:
        if (i < p->count) goto body1;
    after1:
        if (b != 0) pool = func_020b4d38(o);
        r6 = p->ents;
        i = 0;
        o->b85 = 0;
        goto cond2;
    body2:
        {
            E *base;
            E *q;
            s32 x8;
            s32 x9;
            u32 n;
            base = o->e;
            n = o->b85;
            q = base + n;
            MI_CpuFill8(q, 0, 0x10);
            base[n].type = r6->type;
            q->b2 = r6->b1;
            q->f4 = r6->f4;
            switch (r6->type) {
            case 0: case 1:
                q->f8 = func_020b4de8(pool, r6->f4, 2);
                q->state = 2;
                o->b85++;
                break;
            case 2:
                q->f8 = UiTexture_FindByName(r6->f4);
                if (q->f8 != 0) {
                    if (func_020a3f2c(q->f8) != 0) q->state = 0;
                    else q->state = 1;
                } else {
                    q->f8 = func_020b4db4(pool, r6->f4, 3);
                    q->state = 2;
                }
                o->b85++;
                break;
            case 3: {
                s32 r = MsgGroup_GetLoadState(r6->f4);
                switch (r) {
                case 0: {
                    n = r6->b1;
                    if (n == 0xff) n = 8;
                    Msg_LoadGroup(n, r6->f4, 1);
                    q->state = 2;
                    break;
                }
                case 1:
                    q->state = 1;
                    break;
                case 2:
                    q->state = 0;
                    break;
                }
                q->f8 = 0;
                o->b85++;
                break;
            }
            case 4: {
                u8 st;
                if (SystemData_GetTable(r6->f4) != 0) {
                    st = 1;
                } else {
                    SystemData_LoadTable(r6->f4, -1);
                    st = 2;
                }
                q->state = st;
                q->f8 = 0;
                o->b85++;
                break;
            }
            case 5: {
                S5 *s = (S5 *)r6->f4;
                u32 c;
                switch (s->a) {
                case 0:
                    c = s->b != 0 ? 1 : 0;
                    func_02099e50(func_020a48b0(Unit_ResolveSelector(s->f4 & 0xff)), c);
                    break;
                case 1:
                    c = s->b != 0 ? 1 : 0;
                    func_02099e50(func_020a48b0(s->f4), c);
                    break;
                }
                q->f8 = 0;
                q->state = 2;
                o->b85++;
                break;
            }
            case 6: {
                x8 = (u16)r6->f4;
                if ((u32)x8 < 3) {
                    if (data_021316c0[x8] == 0) {
                        OS_SPrintf(buf98, *(u32 *)(data_0211e0f4 + 4 + x8 * 4), Language_GetResourceIndex());
                        q->fc = FileEntry_Open(buf98);
                        x9 = FileEntry_GetSize(q->fc);
                        n = r6->b1;
                        if (n == 0xff) n = 6;
                        data_021316c0[x8] = Mem_AllocFromHeap(n, x9 >= 0 ? x9 : -x9, 5, 1);
                        FileEntry_StartRead(q->fc, data_021316c0[x8], x9);
                        data_021316b4[0] |= 1 << x8;
                        q->state = 2;
                    } else {
                        if (data_021316b4[0] & (1 << x8)) q->state = 1;
                        else q->state = 0;
                    }
                } else {
                    u32 r5;
                    u8 *nm;
                    x9 = (u16)(r6->f4 >> 16);
                    r5 = 0;
                    switch (x8) {
                    case 3:
                        r5 = data_021316b4[3];
                        OS_SPrintf(buf58, data_0211e0f8[3], Language_GetResourceIndex());
                        nm = buf58;
                        break;
                    case 4:
                        r5 = data_021316b4[4];
                        OS_SPrintf(buf58, data_0211e0f8[4], Language_GetResourceIndex());
                        nm = buf58;
                        break;
                    case 5:
                        r5 = data_021316b4[5];
                        OS_SPrintf(buf58, data_0211e0f8[5], Language_GetResourceIndex());
                        nm = buf58;
                        break;
                    }
                    q->fc = FileEntry_OpenPacked(r5, nm, x9, 1);
                    x9 = FileEntry_GetSize(q->fc);
                    n = r6->b1;
                    if (n == 0xff) n = 6;
                    q->f8 = Mem_AllocFromHeap(n, x9 >= 0 ? x9 : -x9, 5, 1);
                    FileEntry_StartRead(q->fc, q->f8, x9);
                    q->state = 2;
                }
                o->b85++;
                break;
            }
            case 7: {
                u32 nm = q->f4;
                OS_SPrintf(buf18, nm, Language_GetResourceCode());
                q->fc = FileEntry_Open(buf18);
                x8 = FileEntry_GetSize(q->fc);
                n = r6->b1;
                if (n == 0xff) n = 5;
                q->f8 = Mem_AllocFromHeap(n, x8 >= 0 ? x8 : -x8, 5, 1);
                FileEntry_StartRead(q->fc, q->f8, x8);
                q->state = 2;
                o->b85++;
                break;
            }
            case 8:
                q->f8 = EventAudio_LoadMidi(q->f4);
                q->state = 2;
                o->b85++;
                break;
            case 9: {
                if (Sound_HasCommonBank(q->f4) != 0) {
                    q->state = 1;
                } else {
                    x9 = 0;
                    goto c9a;
                b9a:
                    if (q->f4 == data_0211b170[x9]) goto d9a;
                    x9++;
                c9a:
                    if ((u32)x9 < 3) goto b9a;
                d9a:
                    if ((u32)x9 < 3) {
                        x9 = 0;
                        goto c9b;
                    b9b:
                        {
                            n = data_0211b170[x9];
                            if (Sound_HasCommonBank(n) != 0) {
                                q->fc = n;
                                Sound_UnloadCommonBanks(n);
                                goto d9b;
                            }
                        }
                        x9++;
                    c9b:
                        if ((u32)x9 < 3) goto b9b;
                    }
                d9b:
                    Sound_RequestCommonBanks(q->f4);
                    q->state = 2;
                }
                q->f8 = 0;
                o->b85++;
                break;
            }
            case 10: {
                u32 v = q->f4;
                u32 s = r6->b1;
                u32 lo = (u16)v;
                u32 hi = (u16)(v >> 16);
                if (s == 0xff) s = 5;
                switch (lo) {
                case 0:
                    ItemIcon_StartBankLoad(hi, s);
                    q->state = 2;
                    break;
                case 1:
                    if (ItemIcon_GetPaletteData(hi) != 0) {
                        q->state = 1;
                    } else {
                        ItemIcon_StartPaletteLoad(s);
                        q->state = 2;
                    }
                    break;
                }
                o->b85++;
                break;
            }
            case 11:
                if (a != 0 || q->f4 == 0) {
                    q->type = 0x10;
                    q->state = 0;
                } else {
                    q->g0 = 0;
                    if (ItemIcon_GetPaletteData() == 0) {
                        ItemIcon_StartPaletteLoad(5);
                        q->g0 = 1;
                    }
                    a = 1;
                    q->g1 = 1;
                    q->state = 2;
                    o->b85++;
                }
                break;
            case 12: {
                S12 *s = (S12 *)q->f4;
                x8 = s->f0;
                q->f8 = func_0206d710(x8, s->h4, s->lo, s->b6);
                if (s->hi == 1) {
                    u16 *h = UnitActor_GetRenderInstanceByUnit(q->f8);
                    h[0x10] = 0;
                    h[0x11] = 0;
                    h[0x12] = 0;
                    func_0206d758(q->f8, func_020e3a70);
                }
                q->f4 = x8;
                q->state = 2;
                o->b85++;
                break;
            }
            case 13:
                if (func_020cbab8() != 0) {
                    q->state = 1;
                } else {
                    if (r6->b1 == 0xff) func_020cb968((u16)r6->f4, 7);
                    else func_020cb968((u16)r6->f4, r6->b1);
                    q->state = 2;
                }
                q->f8 = 0;
                o->b85++;
                break;
            case 15: {
                x8 = func_020e19a0(r6->f4, bufd8, 20);
                x9 = 0;
                goto c15;
            b15:
                {
                    E *b2 = o->e;
                    u32 idx = o->b85;
                    u32 x;
                    b2[idx].type = 2;
                    q = b2 + idx;
                    x = UiTexture_FindByName(bufd8[x9]);
                    q->f8 = x;
                    if (x != 0) {
                        if (func_020a3f2c(x) != 0) q->state = 0;
                        else q->state = 1;
                    } else {
                        q->f8 = func_020b4db4(pool, bufd8[x9], 3);
                        q->state = 2;
                    }
                    o->b85++;
                    x9++;
                }
            c15:
                if (x9 < x8) goto b15;
                break;
            }
            case 16:
                q->state = 0;
                q->f8 = 0;
                o->b85++;
                break;
            default:
                break;
            }
            if (q->type < 14 && q->state == 2) o->f8c |= 1 << q->type;
            r6++;
            i++;
        }
    cond2:
        if (i < p->count) goto body2;
        if (b != 0) func_020b4d90(pool);
        UiObj_SetRect(o, 0, 0, 0x100, 0xc0);
        UiObj_ShowTree(o);
        func_020e3a78(o);
        break;
    }
    case 7: {
        E *q;
        s32 i;
        i = 0;
        goto c7;
    b7:
        {
            q = o->e + i;
            if (q->state == 2) {
                switch (q->type) {
                case 0: case 2:
                    q->state = 3;
                    break;
                case 1: {
                    u32 v = m[1];
                    if (v == 0) {
                        q->fc = func_020e502c(q->f8, o);
                        if (q->fc == 0) q->state = 3;
                    } else if (q->fc != 0) {
                        if (q->f8 == v) q->state = 3;
                    }
                    break;
                }
                }
            }
            i++;
        }
    c7:
        if (i < o->b85) goto b7;
        func_020e3a78(o);
        break;
    }
    case 8:
        func_020e3a78(o);
        break;
    case 2:
        func_020e3eec(o);
        break;
    default:
        break;
    }
    return 0;
}
