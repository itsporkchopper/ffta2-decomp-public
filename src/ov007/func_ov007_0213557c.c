#include "types.h"

typedef struct {
    u8 pad[0x7c];
} E;
typedef struct {
    u8 pad0[0x80];
    u16 h80;
    u8 b82, b83;
    u8 pad1[0xcc - 0x84];
    E e[1];
} S;
extern S *data_ov007_02142960;
extern void func_02009650(void *src, void *dst, u32 n);

#pragma opt_strength_reduction off
u8 func_ov007_0213557c(u32 id, u8 *dst, s32 max)
{
    s32 i = 0;
    if (data_ov007_02142960 != 0 && data_ov007_02142960->h80 == id) {
        goto cond;
body:
        if (i >= max) {
            goto done;
        }
        func_02009650(&data_ov007_02142960->e[i], dst + i * 0x20, 0x20);
        i++;
cond:
        if (i < data_ov007_02142960->b82) goto body;
    }
done:
    return i;
}
#pragma opt_strength_reduction reset
