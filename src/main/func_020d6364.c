#include "types.h"
typedef struct {
    u8 p0[0x38];
    u8 f38;
    u8 p39[0xb];
    u8 f44;
} G;
extern G *data_021315e4;
extern const char data_0211dbdc[];
extern s32 func_020d3d18(void);
extern void func_02006be8(char *buf, const char *fmt, u32 v);
extern u32 func_02013fbc(const char *s);
extern void func_02013fd8(char *d, const char *s);
extern void func_020140a0(char *d, const char *s, u32 n);
BOOL func_020d6364(char *out, u32 *n)
{
    char buf[0x40];
    u32 len;
    if (func_020d3d18() == 0) {
        return 0;
    }
    if (data_021315e4->f44 != 5) {
        return 0;
    }
    if (data_021315e4->f38 == 0xff) {
        return 0;
    }
    if (n == 0) {
        return 0;
    }
    func_02006be8(buf, data_0211dbdc, data_021315e4->f38);
    len = func_02013fbc(buf) + 1;
    if (out != 0) {
        if (*n < len) {
            len = *n - 1;
            func_020140a0(out, buf, len);
            out[len] = 0;
            return 0;
        }
        func_02013fd8(out, buf);
    } else {
        *n = len;
    }
    return 1;
}
