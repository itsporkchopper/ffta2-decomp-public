#pragma opt_strength_reduction off
#include "types.h"

typedef struct {
    s8 state;
    u8 pad1[2];
    u8 type;
    u32 f4;
    u8 pad8[8];
    u32 f10;
    u32 f14;
    u32 f18;
    u32 f1c;
} Ent;

extern u8 data_0212619c[];
extern s8 data_02126194;
extern u8 data_02127704[];
extern Ent data_0212622c[];
extern s32 data_0211be18;

extern void func_0200c57c(u8 *o, u32 a, u32 b);
extern void func_0200c56c(u8 *o, u32 a, u32 b);
extern void func_02020900(void);
extern void func_020097d8(u32 a, u32 b);
extern void func_0200996c(u32 a, u32 b);
extern void func_02009874(u32 a, u32 b);
extern void func_0201df90(void);

void func_0201f850(void)
{
    s32 i;
    Ent *e;
    s32 src;
    s32 rem;
    s32 n;
    for (;;) {
        for (i = 0; i < 0x60; i++) {
            if (data_02127704[i] == 0xff) {
                continue;
            }
            e = &data_0212622c[data_02127704[i]];
            if (e->state != 2) {
                continue;
            }
            data_02127704[i] = 0xff;
            if (e->type == 0) {
                src = e->f10;
            } else {
                src = e->f1c;
            }
            rem = e->f18;
            func_0200c57c(data_0212619c, e->f4 + e->f14, 0);
            for (;;) {
                data_02126194 = 1;
                n = data_0211be18;
                if (rem > n) {
                    rem -= n;
                } else {
                    n = rem;
                    rem = 0;
                }
                func_0200c56c(data_0212619c, src, n);
                if (data_02126194 == 2) {
                    data_02126194 = 0;
                    func_02020900();
                }
                data_02126194 = 0;
                if (rem <= 0) {
                    break;
                }
                src += n;
            }
            switch (e->type) {
            case 0:
                break;
            case 1:
                func_020097d8(e->f1c, e->f10);
                break;
            case 2:
                func_0200996c(e->f1c, e->f10);
                break;
            case 3:
            case 4:
                func_02009874(e->f1c, e->f10);
                break;
            case 5:
            case 6:
            case 7:
                break;
            case 8:
                switch (*(u32 *)e->f1c & 0xf0) {
                case 0x10:
                    func_020097d8(e->f1c, e->f10);
                    break;
                case 0x20:
                    func_02009874(e->f1c, e->f10);
                    break;
                case 0x30:
                    func_0200996c(e->f1c, e->f10);
                    break;
                }
                break;
            }
            e->state = 3;
        }
        func_0201df90();
    }
}
