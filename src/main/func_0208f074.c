#include "types.h"
extern struct { u32 p[3]; u32 f0c; } *data_0212eea8;
extern s32 func_0208f0d4(void);
extern s32 func_0208f268(void);
extern void func_0208f234(void);
extern void func_0201f188(void *);
void func_0208f074(void)
{
    if (func_0208f0d4() != 0) return;
    if (func_0208f268() == 0) {
        func_0208f234();
        data_0212eea8->f0c |= 2;
    } else {
        if (data_0212eea8 != 0) func_0201f188(data_0212eea8);
        data_0212eea8 = 0;
    }
}
