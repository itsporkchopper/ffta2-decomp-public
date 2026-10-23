#include "types.h"
typedef struct { u8 pad[0x84]; } T;
extern T data_0212f50c[];
extern void func_020a2d04(T *);
void func_020a2c4c(void) {
    T *p = data_0212f50c;
    s32 i = 0;
    goto cond;
body:
    func_020a2d04(p);
    i++;
    p++;
cond:
    if (i < 0x18) goto body;
}
