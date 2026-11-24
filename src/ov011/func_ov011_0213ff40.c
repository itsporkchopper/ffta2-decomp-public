#include "types.h"

typedef struct {
    u8 pad0[0x8];
    s32 st;
} Self;

typedef struct {
    u8 pad0[0x5ec];
    u16 h5ec;
    u16 h5ee;
    u8 pad5f0[0x600 - 0x5f0];
    u16 h600;
    u8 pad602[0x620 - 0x602];
    s32 f0 : 1;
    s32 f1 : 1;
} G;

extern G *gPartyMenu;

extern void func_ov011_0213f0b8(void *);
extern void func_ov011_0213eb10(void);
extern void func_020a512c(s32);
extern void func_020a4ed4(s32, s32);
extern s32 func_020a5178(void);
extern s32 func_021121b4(void);
extern void func_ov011_0213fc90(G *);
extern s32 UiResource_AreLoadsComplete(void);
extern void func_ov011_0213ca74(G *);
extern void func_ov011_0213dc54(G *);
extern void func_ov011_0213dad0(G *);
extern s32 func_ov011_0213dc90(G *);
extern s32 func_02084a08(void);
extern s32 func_ov011_0213e4cc(G *);
extern void MsgGroup_Unload(s32);
extern void func_ov011_0213d2fc(G *);
extern s32 func_ov011_0213d340(G *);
extern void func_ov011_0213f154(G *);
extern void func_020a5000(s32);
extern void func_ov011_0213f190(void);

void func_ov011_0213ff40(Self *self) {
    G *g = gPartyMenu;
    switch (self->st) {
    case 3:
        func_ov011_0213f0b8(self);
        func_ov011_0213eb10();
        func_020a512c(5);
        func_020a4ed4(0, 5);
        func_020a4ed4(1, 5);
        func_020a4ed4(2, 5);
        self->st = 4;
        break;
    case 4:
        if (func_020a5178() != 0) {
            if (func_021121b4() != 0) {
                self->st = 5;
            }
        }
        break;
    case 5:
        func_ov011_0213fc90(g);
        self->st = 6;
        break;
    case 6:
        if (UiResource_AreLoadsComplete() != 0) {
            func_ov011_0213ca74(g);
            g->h5ee = 0x16;
            self->st = 9;
        }
        break;
    case 9:
        g->f1 = 1;
        g->h5ec = g->h5ee;
        g->h600 = 1;
        func_ov011_0213dc54(g);
        func_ov011_0213dad0(g);
        self->st = 10;
        break;
    case 10:
        if (func_ov011_0213dc90(g) != 0) {
            if (func_02084a08() != 0) {
                self->st = func_ov011_0213e4cc(g);
            }
        }
        break;
    case 16:
        if (!g->f1) {
            MsgGroup_Unload(0x34);
            func_ov011_0213dc54(g);
            if (g->h600 != 1) {
                g->h5ee = g->h600;
                self->st = 9;
            } else {
                func_ov011_0213d2fc(g);
                self->st = 0x39;
            }
        }
        break;
    case 0x39:
        if (func_ov011_0213d340(g) != 0) {
            if (func_021121b4() != 0) {
                func_ov011_0213f154(g);
                func_020a5000(3);
                func_020a5000(0);
                func_020a5000(1);
                func_020a5000(2);
                func_ov011_0213f190();
                self->st = 2;
            }
        }
        break;
    }
}
