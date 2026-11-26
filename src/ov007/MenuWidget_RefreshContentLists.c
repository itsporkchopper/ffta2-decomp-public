#pragma opt_lifetimes off
#include "types.h"

extern void MenuWidget_SetupStringList(void *, u32, u32);
extern void MenuWidget_SetupIconTextList(void *);
extern void MenuWidget_SetupUnitPreviewList(void *);
extern void func_ov007_0213a268(void *, u32);
extern u8 ItemIcon_CopyTextureAndGetPaletteIndex(u8 *, u32);
extern void func_020b3be0(u32, u32, u32, u32);

typedef struct {
    u8 pad0[5];
    u8 f5;
    u8 pad6[2];
    u8 f8;
} T;

typedef struct {
    u8 pad0[6];
    u16 f6;
    u16 fa;
} E4;

typedef struct {
    u8 pad0[0x84];
    u8 f84;
    u8 pad85;
    u8 f86;
    u8 f87;
    u8 pad88[0x1d7 - 0x88];
    u8 f1d7;
    u32 f1d8;
    u32 f1dc;
    u8 pad1e0[0x2e0 - 0x1e0];
    u8 f2e0[4];
    u8 f2e4[4];
    u8 *f2e8;
    u32 f2ec;
    u8 *f2f0;
    u8 pad2f4[0x30a - 0x2f4];
    u8 f30a;
    u8 pad30b[0x3e4 - 0x30b];
    u32 f3e4;
    u8 pad3e8[8];
    u32 f3f0;
    u32 pad3f4;
    u8 *f3f8;
} S;

#pragma opt_strength_reduction off
void MenuWidget_RefreshContentLists(S *s)
{
    int i;
    u8 *p;
    MenuWidget_SetupStringList(s, s->f1d8, s->f1dc);
    if (s->f86 != 0 && s->f86 != 7) {
        MenuWidget_SetupIconTextList(s);
        MenuWidget_SetupUnitPreviewList(s);
    }
    if (s->f84 == 0 && (s->f86 != 0 && s->f86 != 7)) {
        p = s->f2e8;
        i = 0;
        goto c1;
    b1:
        s->f2e0[i] = ItemIcon_CopyTextureAndGetPaletteIndex(p, *(u16 *)(s->f2f0 + i * 4 + 6));
        p += 0x80;
        i++;
    c1:
        if (i < s->f2f0[5]) goto b1;
        p = s->f2e8 + 0x200;
        i = 0;
        goto c2;
    b2:
        s->f2e4[i] = ItemIcon_CopyTextureAndGetPaletteIndex(p, *(u16 *)(s->f3f8 + i * 4 + 0xa));
        p += 0x80;
        i++;
    c2:
        if (i < s->f3f8[8]) goto b2;
    }
    func_ov007_0213a268(s, s->f87);
    func_020b3be0(s->f3e4, s->f1d7, s->f1d7, 0);
    if (s->f86 != 0 && s->f86 != 7) {
        u32 v = s->f30a;
        if (v == 0xff) {
            v = 0;
        }
        func_020b3be0(s->f3f0, 0, v, 0);
    }
}
