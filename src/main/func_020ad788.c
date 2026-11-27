#include "types.h"
typedef struct { u8 pad[0x2e0]; u32 key; u32 f2e4; u32 f2e8; u32 f2ec; u8 pad2[0x2f4 - 0x2f0]; } B;
typedef struct { u8 e[0x90]; B b[0x18]; } G;
extern G *data_0213050c;
extern struct { u8 pad[0xc0]; u32 fc0; } data_02130510;
extern u32 func_020a5524(u32, u32 *, u32 *, s32);
extern s32 func_020a5970(u32);
extern void MenuGraphics_ResetUnitResourceSlot(void);
extern void func_020ada44(void);
extern void func_020a6ce8(u32, s32);
#pragma opt_strength_reduction off
void func_020ad788(void) {
    s32 i;
    if (data_0213050c == 0) return;
    i = 0;
    goto cond;
body:
    {
        B *b = &data_0213050c->b[i];
        if (b->key != 0 && b->f2e4 == 0 && b->f2ec == 0) {
            b->f2ec = func_020a5524(b->key, &b->f2e4, &b->f2e8, 0);
            if (func_020a5970(b->key) != 0) {
                MenuGraphics_ResetUnitResourceSlot();
            }
        }
    }
    i++;
cond:
    if (i < 0x18) goto body;
    func_020ada44();
    func_020a6ce8(data_02130510.fc0, 1);
}
