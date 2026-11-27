#include "types.h"

typedef struct {
    s32 a;
    s32 pad;
    s32 b;
    s32 pad2;
} E;

typedef struct {
    u8 pad[0x1ed];
    u8 b1ed;
    u8 pad2[4];
    u16 lo : 8;
    u16 flag : 1;
} X;

extern struct {
    E e[32];
    s32 n;
} gEfxCommonFirstHandleKey;
extern X *gEfxCommonFirstInstanceAndFollowingEntriesStorage[][4];

u32 EfxCommon_GetHandleStatus(s32 key)
{
    s32 i;
    X *x;

    i = 0;
    goto cond;
body:
    if (key == gEfxCommonFirstHandleKey.e[i].a) {
        x = gEfxCommonFirstInstanceAndFollowingEntriesStorage[i][0];
        if (x == 0) {
            return 0;
        }
        if (x->flag == 0) {
            return 1;
        }
        switch (x->b1ed) {
        case 0:
            return 2;
        case 1:
            return 3;
        case 2:
            return 3;
        case 3:
            return 5;
        case 4:
            return 4;
        case 5:
            return 4;
        case 6:
            return 4;
        default:
            return 1;
        }
    }
    i++;
cond:
    if (i < 32) goto body;
    return 0;
}
