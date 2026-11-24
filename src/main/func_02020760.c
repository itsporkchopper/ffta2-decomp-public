#include "types.h"

extern s32 data_021277e8;
extern s32 data_021277ec;
extern s8 data_021277e5;

extern void func_02020288(s32 a);
extern void func_02020fac(void);
extern void AudioStream_UpdateVolumeFade(void);
extern void func_0201e204(void);

void func_02020760(void)
{
    s32 a;
    for (;;) {
        a = data_021277ec;
        if (data_021277e8 != a) {
            func_02020288(a);
            data_021277ec = data_021277e8;
            if (data_021277e5 == 1) {
                func_02020fac();
            }
        }
        AudioStream_UpdateVolumeFade();
        func_0201e204();
    }
}
