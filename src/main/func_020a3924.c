#include "types.h"
typedef struct { u8 pad[0xc]; u16 fc; } T;
extern s32 func_020a3b14(u8 *);
extern s32 func_020a3b34(u8 *, s32);
extern T *UiTexture_FindByName(s32);
extern void UiTexture_Release(T *);
extern void Mem_Free(u8 *);
void func_020a3924(u8 *o) {
    s32 buf[20];
    s32 i;
    s32 n;
    T *t;
    if (o == 0) {
        return;
    }
    if (o[2] == 0x80) {
        n = func_020a3b14(o);
        i = 0;
        goto c1;
b1:
        buf[i] = func_020a3b34(o, i) + 1;
        i++;
c1:
        if (i < n) goto b1;
        i = 0;
        goto c2;
b2:
        t = UiTexture_FindByName(buf[i]);
        if (t != 0 && (t->fc & 0x80) != 0) {
            UiTexture_Release(t);
        }
        i++;
c2:
        if (i < n) goto b2;
    }
    Mem_Free(o);
}
