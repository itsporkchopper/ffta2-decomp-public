#include "types.h"
typedef struct { u8 pad[0x1c]; u8 name[0x68]; } T;
extern T data_0212f50c[];
extern s32 func_02014120(void *, s32);
T *func_020a370c(s32 k) {
    T *p;
    s32 i;
    p = data_0212f50c;
    i = 0;
    goto cond;
body:
    if (func_02014120(p->name, k) == 0) {
        return p;
    }
    i++;
    p++;
cond:
    if (i < 0x18) goto body;
    return 0;
}
