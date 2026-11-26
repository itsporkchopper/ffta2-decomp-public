#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_loop_invariants off
#include "types.h"

typedef struct Obj {
    u8 pad0[2];
    s16 s2;
    s32 f4;
    s32 f8;
    s32 fc;
    s32 h;
    s32 f14[12];
    s32 f44;
    s32 f48;
    s32 f4c;
} Obj;

typedef struct {
    s16 s0;
    s16 s2;
    u8 pad4[8];
    s32 c;
    s32 d10;
    s32 f14;
    s32 f18;
    s8 f1c;
    s8 f1d;
    s8 f1e;
    s8 f1f;
    Obj *o;
    s32 f24;
    s32 f28;
    s32 f2c;
} E;

typedef struct {
    s16 w0;
    s16 w2;
    s8 b4;
    u8 pad5;
    s16 w6;
    s32 sz8;
    u8 padc[4];
    u8 d[1];
} Img;
typedef struct {
    u16 a;
    u16 b;
    u16 c;
    s8 d;
    u8 e;
} Loc;
typedef struct {
    u8 pad0[4];
    u8 f4;
    u8 pad5[6];
    u8 fb;
    u16 f6;
} Dummy;
typedef struct {
    u8 pad0[4];
    u8 f4;
    u8 pad5;
    u16 f6;
    u16 f8;
    u8 fa;
    u8 fb;
    u16 fc;
    u16 fe;
    u8 f10;
    u8 f11;
    u8 pad12[6];
} Ent;

typedef struct { void *p; s32 key; } SK;
typedef struct { s16 x, y; } P2;

typedef struct {
    u8 pad0[0xdc];
    s32 *cnt;
    s32 e0;
    u8 pad1[0x13c - 0xe4];
    u8 *t13c;
    u8 *t140;
} G0;

typedef struct { u8 pad[0x10]; Obj *img; } H;
typedef struct { u8 pad[0xc]; void (*cb)(s32); } CB;

extern u8 *gWorldMap;
extern const char gWorldMapTexturePathFmt[];
extern const char gWorldMapAreaPathFmt[];
extern const s32 gWorldMapAreaFileNames[];
extern const char gWorldMapNodeGraPath[];
extern const char gWorldMapAreaTextureKey[];
extern const s32 data_ov003_0213ec60[];

extern void sprintf(void *buf, const char *fmt, ...);
extern void WorldMap_UpdateAreaEfxChoiceCache(void);
extern s32 FileEntry_Open(const char *name);
extern s32 FileEntry_GetSize(s32 h);
extern void *Mem_AllocFromHeap(s32 a, s32 b, s32 c, s32 d);
extern void FileEntry_StartRead(s32 h, void *dst, s32 n);
extern void FileEntry_StartReadRange(s32 h, void *dst, s32 off, s32 n);
extern void FileEntry_Close(s32 h);
extern void Mem_Free(void *p);
extern s32 FileEntry_AreAllDone(void);
extern s32 SaveData_GetByteVariable(u16 a);
extern s32 SaveData_GetFlag(u16 a);
extern void SaveData_SetFlag(u16 a, s32 b);
extern void SaveData_SetByteVariable(u16 a, s32 b);
extern s32 func_020d0f00(u8 a, void *b, void *c);
extern void func_020d0f0c(s32 a, s32 b);
extern Obj *WorldMap_AllocateEffectSlot(void);
extern void WorldMap_BlitNodeImages(void *obj, void *dst, u32 w, s32 start, s32 end, void *buf);
extern void *func_020a4120(void *a, void *b, const char *c, s32 d);
extern void func_020a3828(void *a, void *b, s32 c);
extern s32 UiResource_AreLoadsComplete(void);
extern s32 func_020d3a5c(void);
extern s32 func_020b28f0(s32 a);

#define GP(t, off) (*(t *)(gWorldMap + (off)))

static inline void *alloc(s32 sz)
{
    s32 ge;
    s32 a = sz;
    ge = sz < 0 ? 0 : (a = sz, 1);
    if (a < 0) {
        a = -a;
    }
    return Mem_AllocFromHeap(6, a, 3, ge);
}

static inline void *alloc2(s32 sz)
{
    s32 ge;
    s32 a = sz;
    ge = sz < 0 ? 0 : (a = sz, 1);
    return Mem_AllocFromHeap(6, a >= 0 ? a : -a, 3, ge);
}

void WorldMap_LoadAreaMap(CB *cb)
{
    u8 buf[0x30];
    Loc loc;
    s32 i, k;
    s32 h1, h2, h3;
    Img *img;
    u8 *pixels;
    s32 start, end, idx, j;
    s32 cur;
    s32 tm;
    s32 *cnt;
    P2 *pts;
    s32 v;
    u8 *p;
    s32 r9;
    Obj *o;
    SK *arr;
    void *res;
    Ent *e;
    s32 n;

    sprintf(buf, gWorldMapTexturePathFmt, GP(s16, 0x100));
    WorldMap_UpdateAreaEfxChoiceCache();
    h1 = FileEntry_Open((char *)buf);
    v = FileEntry_GetSize(h1);
    img = alloc(v);
    FileEntry_StartRead(h1, img, v);

    sprintf(buf, gWorldMapAreaPathFmt, GP(s16, 0x100), gWorldMapAreaFileNames[GP(s16, 0x100)]);
    h2 = FileEntry_Open((char *)buf);
    v = FileEntry_GetSize(h2);
    GP(void *, 0xdc) = alloc(v);
    FileEntry_StartRead(h2, GP(void *, 0xdc), v);

    p = GP(u8 *, 0x13c) + SaveData_GetByteVariable(0x16) * 8;
    start = p[1];
    end = p[2];
    h3 = FileEntry_Open(gWorldMapNodeGraPath);
    v = (end - start + 1) * 0x810;
    GP(void *, 0x8370) = Mem_AllocFromHeap(6, 0x600, 3, 1);
    GP(void *, 0xe0) = alloc2(v);
    FileEntry_StartReadRange(h3, GP(void *, 0xe0), start * 0x810, v);
    file_wait:
    if (FileEntry_AreAllDone() == 0) {
        cb->cb(1);
        goto file_wait;
    }
    FileEntry_Close(h1);
    FileEntry_Close(h2);
    FileEntry_Close(h3);

    loc.a = 0;
    loc.b = img->w0;
    loc.c = img->w2;
    pixels = img->d;
    loc.d = img->b4;
    loc.e = 1;
    WorldMap_BlitNodeImages(cb, pixels, loc.b, start, end, buf);
    h2 = img->sz8;
    res = func_020a4120(&loc, pixels, gWorldMapAreaTextureKey, 1);
    func_020a3828(res, pixels + h2, img->w6);
    texture_wait:
    if (UiResource_AreLoadsComplete() == 0) {
        cb->cb(1);
        goto texture_wait;
    }
    GP(u32, 0x114) = 0x3f000000;
    GP(s32, 0x8378) = 0;
    GP(void *, 0x8368) = res;
    Mem_Free(img);
    k = 0;
    o = WorldMap_AllocateEffectSlot();
    GP(Obj *, 0x1c4) = o;
    o->f44 = 0x1000;
    o->s2 = 1;
    o->f4 = k;
    o->f8 = k;
    o->f4c = k;
    o->f48 = 0x15fd8;
    o->h = func_020d0f00(1, &o->f14[0], &o->f4c);
    func_020d0f0c(o->h, 1);
    cnt = GP(s32 *, 0xdc);
    n = cnt[0];
    pts = (P2 *)(cnt + 2);
    k++;
    GP(void *, 0x8360) = alloc(n * 0x30);
    GP(s32, 0x8364) = n;
    tm = func_020d3a5c();
    j = 0;
    idx = start;
    do {
        e = (Ent *)(GP(u8 *, 0x140) + idx * 0x18);
        cur = e->f4;
        if (e->fb != 0) {
            if (e->f6 != 0) {
                if (e->f6 <= tm) {
                    cur = e->fb;
                }
            }
            if (e->f8 != 0) {
                if (e->fa == SaveData_GetByteVariable(e->f8)) {
                    cur = e->fb;
                }
            }
        }
        if (e->f11 != 0) {
            if (e->fc != 0) {
                if (e->fc <= tm) {
                    cur = e->f11;
                }
            }
            if (e->fe != 0) {
                if (e->f10 == SaveData_GetByteVariable(e->fe)) {
                    cur = e->f11;
                }
            }
        }
        if (cur != 0) {
            if (cur == 9) goto node_nine;
            if (cur != 0xa && cur != 0xb) goto node_create;
            {
                s32 x = SaveData_GetByteVariable(idx + 0xe4);
                if (x == 9) {
                    cur = x;
                    goto node_create;
                }
                SaveData_SetByteVariable(idx + 0xe4, (u8)cur);
                goto node_create;
            }
node_nine:
            {
                s32 x = SaveData_GetByteVariable(idx + 0xe4);
                if (x != 0 && x != cur) {
                    SaveData_SetFlag(idx + 0x58d, 1);
                    cur = x;
                }
            }
node_create:
            o = WorldMap_AllocateEffectSlot();
            ((Obj **)(gWorldMap + 0x1c4))[k] = o;
            o->f44 = 0x1000;
            o->s2 = 1;
            o->f4 = (pts + idx - start)->x << 12;
            o->f8 = (pts + idx - start)->y << 12;
            o->fc = 0;
            o->f48 = 0x163c0;
            o->f4c = 0;
            o->h = func_020d0f00(cur, &o->f14[0], &o->f4c);
            func_020d0f0c(o->h, 1);
            k++;
            GP(E *, 0x8360)[j].s0 = 1;
            GP(E *, 0x8360)[j].s2 = 0;
            GP(E *, 0x8360)[j].c = pts[j].x;
            GP(E *, 0x8360)[j].d10 = pts[j].y;
            GP(E *, 0x8360)[j].f1c = 1;
            GP(E *, 0x8360)[j].f1d = 0x1e;
            GP(E *, 0x8360)[j].f1e = 0;
            GP(E *, 0x8360)[j].o = o;
        
        } else {
            GP(E *, 0x8360)[j].s0 = 0;
            GP(E *, 0x8360)[j].s2 = 0;
            GP(E *, 0x8360)[j].c = pts[j].x;
            GP(E *, 0x8360)[j].d10 = pts[j].y;
            GP(E *, 0x8360)[j].f1c = 0;
            GP(E *, 0x8360)[j].f1d = 0;
            GP(E *, 0x8360)[j].f1e = 0;
            GP(E *, 0x8360)[j].o = 0;
        }
        GP(E *, 0x8360)[j].f24 = 0x163c0;
        GP(E *, 0x8360)[j].f2c = 0x163c0;
        GP(E *, 0x8360)[j].f28 = 0x163c0;
        GP(E *, 0x8360)[j].f14 = cur;
        GP(E *, 0x8360)[j].f18 = idx;
        GP(E *, 0x8360)[j].f1f = 1;
        j++;
        if (idx == end) break;
        idx++;
    } while (1);
    o = WorldMap_AllocateEffectSlot();
    GP(Obj *, 0x887c) = o;
    o->f44 = 0x1000;
    o->s2 = 2;
    o->f4c = 0;
    o->f4 = 0;
    o->f8 = 0;
    o->f48 = func_020b28f0(GP(s32, 0x15c));
    {
        s32 t = -1;
        switch (GP(u32, 0x8398)) {
        case 0: t = 0x15; break;
        case 1: t = 0x16; break;
        case 2: t = 0x17; break;
        case 3: t = 0x18; break;
        }
        o->h = func_020d0f00(t, &o->f14[0], &o->f4c);
    }
    func_020d0f0c(o->h, 1);
    arr = alloc(n * 8);
    k = 0;
    goto fill_test;
fill_body: {
        arr[k].p = &GP(E *, 0x8360)[k];
        arr[k].key = GP(E *, 0x8360)[k].d10;
    }
    k++;
fill_test:
    if (k < n) goto fill_body;
    idx = 0;
    goto sort_outer_test;
sort_outer_body:
    k = idx + 1;
    goto sort_inner_test;
sort_inner_body: {
            if (arr[idx].key > arr[k].key) {
                void *tp = arr[k].p;
                s32 tk = arr[k].key;
                arr[k].key = arr[idx].key;
                arr[k].p = arr[idx].p;
                arr[idx].key = tk;
                arr[idx].p = tp;
            }
        }
    k++;
sort_inner_test:
    if (k < n) goto sort_inner_body;
    idx++;
sort_outer_test:
    if (idx < n) goto sort_outer_body;
    k = 0;
    goto depth_test;
depth_body: {
        E *q = arr[k].p;
        q->f2c = data_ov003_0213ec60[k * 3];
        q->f28 = data_ov003_0213ec60[k * 3 + 1];
        q->f24 = data_ov003_0213ec60[k * 3 + 2];
        if (q->o != 0) {
            q->o->f48 = q->f2c;
        }
    }
    k++;
depth_test:
    if (k < n) goto depth_body;
    Mem_Free(arr);
}
